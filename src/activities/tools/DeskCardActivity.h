#pragma once

#include <string>

#include "../Activity.h"

class DeskCardActivity final : public Activity {
  enum State { IDLE, FETCHING, DISPLAYING, ERROR_STATE };

  State state = IDLE;
  std::string status = "Listening for DeskCard wake";
  unsigned long lastBlePollMs = 0;

  bool connectWifi();
  bool fetchFrame(std::string& out);
  bool renderBmpFrame(const std::string& bmp);
  void refreshFrame(bool sleepAfterRender);
  void enterSleepCard();
  bool pollBleWake();

 public:
  explicit DeskCardActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
      : Activity("DeskCard", renderer, mappedInput) {}

  void onEnter() override;
  void onExit() override;
  void loop() override;
  void render(RenderLock&&) override;
  bool preventAutoSleep() override { return true; }
};
