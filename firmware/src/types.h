#pragma once
#include <Arduino.h>

enum class AppMode : uint8_t {
  EYES_COMPANION,
  VOICE_MEMO,
  FLASHCARDS,
  IR_REMOTE,
  TIMER_CLOCK,
  BRIDGE_STATUS
};

enum class ButtonId : uint8_t {
  NONE = 0,
  SELECT,
  LEFT,
  UP,
  RIGHT,
  DOWN
};

struct SystemStatus {
  float batteryVolts;
  uint8_t batteryPct;
  bool bridgeEnabled;
  bool onstepClientConnected;
  bool recordingMemo;
  AppMode mode;
};
