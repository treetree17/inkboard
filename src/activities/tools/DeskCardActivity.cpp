#include "DeskCardActivity.h"

#include <BLEAdvertisedDevice.h>
#include <BLEDevice.h>
#include <BLEScan.h>
#include <HalDisplay.h>
#include <HTTPClient.h>
#include <I18n.h>
#include <InputManager.h>
#include <WiFi.h>
#include <esp_sleep.h>

#include "WifiCredentialStore.h"
#include "components/UITheme.h"
#include "fontIds.h"

static constexpr const char* DESKCARD_WAKE_SERVICE = "x4-deskcard";
static constexpr const char* DESKCARD_URL = "http://deskcard.local/x4/frame.bmp";
static constexpr int DESKCARD_WIDTH = 800;
static constexpr int DESKCARD_HEIGHT = 480;
static constexpr size_t DESKCARD_BYTES = DESKCARD_WIDTH * DESKCARD_HEIGHT / 8;

static uint16_t readLe16(const uint8_t* p) {
  return static_cast<uint16_t>(p[0]) | (static_cast<uint16_t>(p[1]) << 8);
}

static uint32_t readLe32(const uint8_t* p) {
  return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
         (static_cast<uint32_t>(p[2]) << 16) | (static_cast<uint32_t>(p[3]) << 24);
}

void DeskCardActivity::onEnter() {
  Activity::onEnter();
  BLEDevice::init("X4 DeskCard");
  status = "BLE wake listener ready";
  state = IDLE;
  requestUpdate();
}

void DeskCardActivity::onExit() {
  WiFi.disconnect(false);
  WiFi.mode(WIFI_OFF);
  BLEDevice::deinit(false);
  Activity::onExit();
}

bool DeskCardActivity::connectWifi() {
  if (WiFi.status() == WL_CONNECTED) return true;

  const auto& ssid = WIFI_STORE.getLastConnectedSsid();
  const auto* cred = ssid.empty() ? nullptr : WIFI_STORE.findCredential(ssid);
  if (!cred) {
    status = "No saved WiFi credentials";
    return false;
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(cred->ssid.c_str(), cred->password.c_str());
  for (int i = 0; i < 100; i++) {
    if (WiFi.status() == WL_CONNECTED) return true;
    delay(100);
  }
  WiFi.disconnect(false);
  WiFi.mode(WIFI_OFF);
  status = "WiFi connect timeout";
  return false;
}

bool DeskCardActivity::fetchFrame(std::string& out) {
  HTTPClient http;
  if (!http.begin(DESKCARD_URL)) {
    status = "HTTP begin failed";
    return false;
  }
  const int code = http.GET();
  if (code != HTTP_CODE_OK) {
    status = "Frame HTTP error";
    http.end();
    return false;
  }
  if (http.getSize() > 0 && http.getSize() < 62) {
    status = "Frame response too small";
    http.end();
    return false;
  }
  WiFiClient* stream = http.getStreamPtr();
  out.clear();
  out.reserve(static_cast<size_t>(http.getSize() > 0 ? http.getSize() : DESKCARD_BYTES + 128));
  uint8_t buf[512];
  while (http.connected()) {
    const size_t available = stream->available();
    if (available == 0) {
      if (http.getSize() > 0 && out.size() >= static_cast<size_t>(http.getSize())) break;
      delay(10);
      continue;
    }
    const int n = stream->readBytes(buf, std::min(sizeof(buf), available));
    out.append(reinterpret_cast<const char*>(buf), n);
  }
  http.end();
  return true;
}

bool DeskCardActivity::renderBmpFrame(const std::string& bmp) {
  if (bmp.size() < 62) {
    status = "Invalid BMP header";
    return false;
  }
  const auto* data = reinterpret_cast<const uint8_t*>(bmp.data());
  if (data[0] != 'B' || data[1] != 'M') {
    status = "Expected BMP frame";
    return false;
  }
  const uint32_t pixelOffset = readLe32(data + 10);
  const int32_t width = static_cast<int32_t>(readLe32(data + 18));
  const int32_t heightRaw = static_cast<int32_t>(readLe32(data + 22));
  const uint16_t planes = readLe16(data + 26);
  const uint16_t bpp = readLe16(data + 28);
  const uint32_t compression = readLe32(data + 30);

  if (width != DESKCARD_WIDTH || (heightRaw != DESKCARD_HEIGHT && heightRaw != -DESKCARD_HEIGHT) ||
      planes != 1 || bpp != 1 || compression != 0) {
    status = "BMP must be 800x480 1-bit BI_RGB";
    return false;
  }

  const size_t rowStride = ((DESKCARD_WIDTH + 31) / 32) * 4;
  if (pixelOffset + rowStride * DESKCARD_HEIGHT > bmp.size()) {
    status = "BMP pixel data truncated";
    return false;
  }

  renderer.setOrientation(GfxRenderer::LandscapeCounterClockwise);
  renderer.clearScreen();
  const bool topDown = heightRaw < 0;
  for (int y = 0; y < DESKCARD_HEIGHT; y++) {
    const int srcY = topDown ? y : (DESKCARD_HEIGHT - 1 - y);
    const uint8_t* row = data + pixelOffset + srcY * rowStride;
    for (int x = 0; x < DESKCARD_WIDTH; x++) {
      const bool bit = (row[x / 8] >> (7 - (x % 8))) & 1;
      renderer.drawPixel(x, y, !bit);
    }
  }
  renderer.displayBuffer(HalDisplay::FULL_REFRESH);
  return true;
}

void DeskCardActivity::refreshFrame(bool sleepAfterRender) {
  state = FETCHING;
  status = "Fetching DeskCard frame";
  requestUpdateAndWait();

  bool ok = false;
  std::string bmp;
  if (connectWifi() && fetchFrame(bmp)) {
    ok = renderBmpFrame(bmp);
  }

  WiFi.disconnect(false);
  delay(100);
  WiFi.mode(WIFI_OFF);

  state = ok ? DISPLAYING : ERROR_STATE;
  if (ok) status = sleepAfterRender ? "Rendered, entering sleep" : "Rendered";
  requestUpdate();
  if (ok && sleepAfterRender) {
    delay(500);
    enterSleepCard();
  }
}

void DeskCardActivity::enterSleepCard() {
  WiFi.disconnect(false);
  WiFi.mode(WIFI_OFF);
  BLEDevice::deinit(false);
  esp_deep_sleep_enable_gpio_wakeup(1ULL << InputManager::POWER_BUTTON_PIN, ESP_GPIO_WAKEUP_GPIO_LOW);
  esp_deep_sleep_start();
}

bool DeskCardActivity::pollBleWake() {
  if (millis() - lastBlePollMs < 5000) return false;
  lastBlePollMs = millis();

  BLEScan* scan = BLEDevice::getScan();
  scan->setActiveScan(false);
  BLEScanResults* results = scan->start(1, false);
  const int count = results ? results->getCount() : 0;
  bool found = false;
  for (int i = 0; i < count; i++) {
    BLEAdvertisedDevice device = results->getDevice(i);
    if ((device.haveName() && device.getName().indexOf(DESKCARD_WAKE_SERVICE) >= 0) ||
        (device.haveServiceUUID() && device.getServiceUUID().toString().indexOf(DESKCARD_WAKE_SERVICE) >= 0)) {
      found = true;
      break;
    }
  }
  scan->clearResults();
  return found;
}

void DeskCardActivity::loop() {
  if (mappedInput.wasReleased(MappedInputManager::Button::Back)) {
    finish();
    return;
  }
  if (mappedInput.wasReleased(MappedInputManager::Button::Confirm)) {
    refreshFrame(false);
    return;
  }
  if (mappedInput.wasReleased(MappedInputManager::Button::Right)) {
    enterSleepCard();
    return;
  }
  if (state == IDLE && pollBleWake()) {
    refreshFrame(true);
  }
}

void DeskCardActivity::render(RenderLock&&) {
  const auto& metrics = UITheme::getInstance().getMetrics();
  const auto pageWidth = renderer.getScreenWidth();
  renderer.clearScreen();
  GUI.drawHeader(renderer, Rect{0, metrics.topPadding, pageWidth, metrics.headerHeight}, "DeskCard");
  renderer.drawCenteredText(UI_12_FONT_ID, metrics.topPadding + metrics.headerHeight + 60, status.c_str(), true,
                            EpdFontFamily::BOLD);
  renderer.drawCenteredText(UI_10_FONT_ID, metrics.topPadding + metrics.headerHeight + 110,
                            "BLE wake, Confirm refresh, Right sleep card");
  const auto labels = mappedInput.mapLabels(tr(STR_BACK), tr(STR_REFRESH), "", "Sleep");
  GUI.drawButtonHints(renderer, labels.btn1, labels.btn2, labels.btn3, labels.btn4);
  renderer.displayBuffer();
}
