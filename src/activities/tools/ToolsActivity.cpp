#include "ToolsActivity.h"

#include <GfxRenderer.h>
#include <I18n.h>

#include "CaroActivity.h"
#include "ChessActivity.h"
#include "ClockActivity.h"
#include "DeskCardActivity.h"
#include "MinesweeperActivity.h"
#include "PomodoroActivity.h"
#include "ReadingStatsActivity.h"
#include "SleepImagePickerActivity.h"
#include "SudokuActivity.h"
#include "TwentyFortyEightActivity.h"
#include "VirtualPetActivity.h"
#include "WeatherActivity.h"
#include "../flashcard/FlashcardDeckListActivity.h"
#include "CrossPetSettings.h"
#include "OpdsServerStore.h"
#include "activities/apps/AppCategoryActivity.h"
#include "activities/apps/BarcodeActivity.h"
#include "activities/apps/BleProximityActivity.h"
#include "activities/apps/BleScannerActivity.h"
#include "activities/apps/CalculatorActivity.h"
#include "activities/apps/CasinoActivity.h"
#include "activities/apps/CipherActivity.h"
#include "activities/apps/CountdownActivity.h"
#include "activities/apps/DiceRollerActivity.h"
#include "activities/apps/EtchASketchActivity.h"
#include "activities/apps/EventLoggerActivity.h"
#include "activities/apps/GameOfLifeActivity.h"
#include "activities/apps/HabitTrackerActivity.h"
#include "activities/apps/HostScannerActivity.h"
#include "activities/apps/MatrixRainActivity.h"
#include "activities/apps/MazeActivity.h"
#include "activities/apps/MedicalCardActivity.h"
#include "activities/apps/MorseCodeActivity.h"
#include "activities/apps/QrGeneratorActivity.h"
#include "activities/apps/SdFileBrowserActivity.h"
#include "activities/apps/SignalTriangulationActivity.h"
#include "activities/apps/SnakeActivity.h"
#include "activities/apps/SweepActivity.h"
#include "activities/apps/TetrisActivity.h"
#include "activities/apps/TotpActivity.h"
#include "activities/apps/TrackerDetectorActivity.h"
#include "activities/apps/UnitConverterActivity.h"
#include "activities/apps/VendorOuiActivity.h"
#include "activities/apps/VoronoiActivity.h"
#include "activities/apps/WifiCredsActivity.h"
#include "activities/apps/WifiHeatMapActivity.h"
#include "activities/apps/WifiScannerActivity.h"
#include "activities/browser/OpdsBookBrowserActivity.h"
#include "activities/settings/OpdsServerListActivity.h"
#include "components/UITheme.h"
#include "fontIds.h"

void ToolsActivity::buildMenu() {
  menuEntries.clear();

  menuEntries.push_back({tr(STR_FILE_TRANSFER), [this] { activityManager.goToFileTransfer(); }});

  if (PET_SETTINGS.appClock)
    menuEntries.push_back({tr(STR_CLOCK), [this] { activityManager.pushActivity(std::make_unique<ClockActivity>(renderer, mappedInput)); }});
  if (PET_SETTINGS.appWeather)
    menuEntries.push_back({tr(STR_WEATHER), [this] { activityManager.pushActivity(std::make_unique<WeatherActivity>(renderer, mappedInput)); }});
  if (PET_SETTINGS.appPomodoro)
    menuEntries.push_back({tr(STR_POMODORO), [this] { activityManager.pushActivity(std::make_unique<PomodoroActivity>(renderer, mappedInput)); }});
  if (PET_SETTINGS.appVirtualPet)
    menuEntries.push_back({tr(STR_VIRTUAL_PET), [this] { activityManager.pushActivity(std::make_unique<VirtualPetActivity>(renderer, mappedInput)); }});
  if (PET_SETTINGS.appReadingStats)
    menuEntries.push_back({tr(STR_READING_STATS_APP), [this] { activityManager.pushActivity(std::make_unique<ReadingStatsActivity>(renderer, mappedInput)); }});
  if (PET_SETTINGS.appSleepImagePicker)
    menuEntries.push_back({tr(STR_SLEEP_IMAGE_PICKER), [this] { activityManager.pushActivity(std::make_unique<SleepImagePickerActivity>(renderer, mappedInput)); }});
  if (PET_SETTINGS.appFlashcard)
    menuEntries.push_back({tr(STR_FLASHCARD), [this] { activityManager.pushActivity(std::make_unique<FlashcardDeckListActivity>(renderer, mappedInput)); }});

  if (OPDS_STORE.hasServers()) {
    menuEntries.push_back({tr(STR_OPDS_BROWSER), [this] {
      const auto& servers = OPDS_STORE.getServers();
      if (servers.size() == 1) {
        activityManager.pushActivity(std::make_unique<OpdsBookBrowserActivity>(renderer, mappedInput, servers[0]));
      } else {
        activityManager.pushActivity(std::make_unique<OpdsServerListActivity>(renderer, mappedInput, true));
      }
    }});
  }

  if (PET_SETTINGS.appGames) {
    menuEntries.push_back({tr(STR_CHESS), [this] { activityManager.pushActivity(std::make_unique<ChessActivity>(renderer, mappedInput)); }});
    menuEntries.push_back({tr(STR_CARO), [this] { activityManager.pushActivity(std::make_unique<CaroActivity>(renderer, mappedInput)); }});
    menuEntries.push_back({tr(STR_SUDOKU), [this] { activityManager.pushActivity(std::make_unique<SudokuActivity>(renderer, mappedInput)); }});
    menuEntries.push_back({tr(STR_MINESWEEPER), [this] { activityManager.pushActivity(std::make_unique<MinesweeperActivity>(renderer, mappedInput)); }});
    menuEntries.push_back({tr(STR_2048), [this] { activityManager.pushActivity(std::make_unique<TwentyFortyEightActivity>(renderer, mappedInput)); }});
    menuEntries.push_back({"Biscuit Games", [this] {
      std::vector<AppCategoryActivity::AppEntry> entries = {
          {"Casino", "Slots, blackjack, roulette, coin flip, high/low, loot box", UIIcon::File, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<CasinoActivity>(r, m); }},
          {"Snake", "Classic snake game", UIIcon::File, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<SnakeActivity>(r, m); }},
          {"Tetris", "Block stacking", UIIcon::File, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<TetrisActivity>(r, m); }},
          {"Maze", "Navigate random mazes", UIIcon::File, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<MazeActivity>(r, m); }},
          {"Dice Roller", "Roll dice with animation", UIIcon::File, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<DiceRollerActivity>(r, m); }},
          {"Game of Life", "Conway cellular automaton", UIIcon::File, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<GameOfLifeActivity>(r, m); }},
          {"Voronoi", "Generate Voronoi patterns", UIIcon::File, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<VoronoiActivity>(r, m); }},
          {"Matrix Rain", "Digital rain effect", UIIcon::File, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<MatrixRainActivity>(r, m); }},
      };
      activityManager.pushActivity(std::make_unique<AppCategoryActivity>(renderer, mappedInput, "Biscuit Games", std::move(entries), false, 5));
    }});
  }

  menuEntries.push_back({"Biscuit Tools", [this] {
    std::vector<AppCategoryActivity::AppEntry> entries = {
        {"Calculator", "Basic calculator", UIIcon::File, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<CalculatorActivity>(r, m); }},
        {"QR Generator", "Generate QR codes from text", UIIcon::Image, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<QrGeneratorActivity>(r, m); }},
        {"Barcode Generator", "Code 128, Code 39, EAN-13", UIIcon::Image, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<BarcodeActivity>(r, m); }},
        {"Morse Code", "Encode and decode morse", UIIcon::Text, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<MorseCodeActivity>(r, m); }},
        {"Unit Converter", "Convert common units", UIIcon::File, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<UnitConverterActivity>(r, m); }},
        {"Cipher Tools", "ROT13, Caesar, Vigenere, XOR", UIIcon::Text, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<CipherActivity>(r, m); }},
        {"TOTP Authenticator", "Offline 2FA codes", UIIcon::Settings, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<TotpActivity>(r, m); }},
        {"Habit Tracker", "Daily habits with streaks", UIIcon::Recent, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<HabitTrackerActivity>(r, m); }},
        {"Countdown", "Big countdown timer", UIIcon::Recent, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<CountdownActivity>(r, m); }},
        {"Etch-A-Sketch", "Draw on the e-ink screen", UIIcon::Image, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<EtchASketchActivity>(r, m); }},
        {"Medical Card", "Emergency medical info", UIIcon::Text, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<MedicalCardActivity>(r, m); }},
        {"File Browser", "Browse SD files", UIIcon::Folder, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<SdFileBrowserActivity>(r, m); }},
        {"WiFi QR Share", "Share WiFi credentials as QR", UIIcon::Wifi, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<WifiCredsActivity>(r, m); }},
        {"Event Logger", "Timestamped notes", UIIcon::Text, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<EventLoggerActivity>(r, m); }},
    };
    activityManager.pushActivity(std::make_unique<AppCategoryActivity>(renderer, mappedInput, "Biscuit Tools", std::move(entries), false, 4));
  }});

  menuEntries.push_back({"DeskCard", [this] { activityManager.pushActivity(std::make_unique<DeskCardActivity>(renderer, mappedInput)); }});

  menuEntries.push_back({"Passive Network", [this] {
    std::vector<AppCategoryActivity::AppEntry> entries = {
        {"WiFi Scanner", "APs, signal and channels", UIIcon::Wifi, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<WifiScannerActivity>(r, m); }},
        {"BLE Scanner", "Standard BLE device scan", UIIcon::Hotspot, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<BleScannerActivity>(r, m); }},
        {"Tracker Detector", "Detect nearby tracker beacons", UIIcon::Hotspot, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<TrackerDetectorActivity>(r, m); }},
        {"Security Sweep", "Passive WiFi/BLE sweep", UIIcon::Settings, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<SweepActivity>(r, m); }},
        {"Host Scanner", "Find devices on local network", UIIcon::Wifi, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<HostScannerActivity>(r, m); }},
        {"Vendor Lookup", "Identify maker by MAC OUI", UIIcon::Library, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<VendorOuiActivity>(r, m); }},
        {"BLE Proximity", "Track BLE RSSI", UIIcon::Hotspot, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<BleProximityActivity>(r, m); }},
        {"WiFi Heat Map", "Log AP RSSI points", UIIcon::Wifi, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<WifiHeatMapActivity>(r, m); }},
        {"Signal Locator", "Three-point WiFi RSSI locator", UIIcon::Wifi, [](GfxRenderer& r, MappedInputManager& m) { return std::make_unique<SignalTriangulationActivity>(r, m); }},
    };
    activityManager.pushActivity(std::make_unique<AppCategoryActivity>(renderer, mappedInput, "Passive Network", std::move(entries), false, 0));
  }});
}

void ToolsActivity::onEnter() {
  Activity::onEnter();
  buildMenu();
  selectorIndex = 0;
  requestUpdate();
}

void ToolsActivity::loop() {
  const int menuCount = static_cast<int>(menuEntries.size());

  buttonNavigator.onNext([this, menuCount] {
    selectorIndex = ButtonNavigator::nextIndex(selectorIndex, menuCount);
    requestUpdate();
  });

  buttonNavigator.onPrevious([this, menuCount] {
    selectorIndex = ButtonNavigator::previousIndex(selectorIndex, menuCount);
    requestUpdate();
  });

  if (mappedInput.wasReleased(MappedInputManager::Button::Confirm)) {
    if (selectorIndex >= 0 && selectorIndex < menuCount) {
      menuEntries[selectorIndex].launch();
    }
  }

  if (mappedInput.wasReleased(MappedInputManager::Button::Back)) {
    finish();
  }
}

void ToolsActivity::render(RenderLock&&) {
  const auto& metrics = UITheme::getInstance().getMetrics();
  const auto pageWidth = renderer.getScreenWidth();
  const auto pageHeight = renderer.getScreenHeight();
  const int menuCount = static_cast<int>(menuEntries.size());

  renderer.clearScreen();

  GUI.drawHeader(renderer, Rect{0, metrics.topPadding, pageWidth, metrics.headerHeight}, tr(STR_TOOLS));

  const int menuTop = metrics.topPadding + metrics.headerHeight + metrics.verticalSpacing;
  const int menuHeight = pageHeight - menuTop - metrics.buttonHintsHeight - metrics.verticalSpacing;

  GUI.drawList(renderer, Rect{0, menuTop, pageWidth, menuHeight}, menuCount, selectorIndex,
               [this](int index) -> std::string { return menuEntries[index].label; });

  const auto labels = mappedInput.mapLabels(tr(STR_BACK), tr(STR_SELECT), tr(STR_DIR_UP), tr(STR_DIR_DOWN));
  GUI.drawButtonHints(renderer, labels.btn1, labels.btn2, labels.btn3, labels.btn4);

  renderer.displayBuffer();
}
