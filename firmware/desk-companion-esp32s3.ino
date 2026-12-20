#include <Arduino.h>
#include <WiFi.h>
#include "src/config.h"
#include "src/types.h"
#include "src/input_manager.h"
#include "src/audio_manager.h"
#include "src/ir_manager.h"
#include "src/ui_manager.h"
#include "src/onstep_bridge.h"

namespace {
  SemaphoreHandle_t stateMutex;
  SystemStatus status = {
    .batteryVolts = 3.85f,
    .batteryPct = 60,
    .bridgeEnabled = true,
    .onstepClientConnected = false,
    .recordingMemo = false,
    .mode = AppMode::EYES_COMPANION
  };
  int flashcardIndex = 0;
  uint32_t timerSeconds = 0;
  uint32_t memoCounter = 1;
}

void taskNetAndBridge(void* pv) {
  // Wi-Fi AP/STA সেটআপ তোমার প্রয়োজন অনুযায়ী এখানে রাখো
  onstepBridgeInit();

  for (;;) {
    onstepBridgePoll();

    if (xSemaphoreTake(stateMutex, pdMS_TO_TICKS(5)) == pdTRUE) {
      status.onstepClientConnected = onstepBridgeHasClient();
      xSemaphoreGive(stateMutex);
    }
    vTaskDelay(pdMS_TO_TICKS(1));
  }
}

void taskUiAndInputs(void* pv) {
  inputInit();
  uiInit();

  ButtonId lastBtn = ButtonId::NONE;
  uint32_t lastBatMs = 0;
  uint32_t lastTickMs = millis();

  for (;;) {
    uint32_t now = millis();
    ButtonId btn = readResistorLadderButton();

    if (btn != ButtonId::NONE && btn != lastBtn) {
      if (xSemaphoreTake(stateMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
        if (btn == ButtonId::RIGHT) {
          status.mode = (AppMode)(((uint8_t)status.mode + 1) % 6);
        } else if (btn == ButtonId::LEFT) {
          status.mode = (AppMode)(((uint8_t)status.mode + 5) % 6);
        } else if (btn == ButtonId::SELECT) {
          if (status.mode == AppMode::VOICE_MEMO) {
            if (!status.recordingMemo) {
              char path[32];
              snprintf(path, sizeof(path), "/memos/m%lu.pcm", (unsigned long)memoCounter++);
              status.recordingMemo = audioStartMemo(path);
            } else {
              audioStopMemo();
              status.recordingMemo = false;
            }
          } else if (status.mode == AppMode::IR_REMOTE) {
            irSendNec(0x00FF, 0x45); // উদাহরণ রিমোট কোড
          } else if (status.mode == AppMode::BRIDGE_STATUS) {
            status.bridgeEnabled = !status.bridgeEnabled;
            onstepBridgeSetEnabled(status.bridgeEnabled);
          }
        } else if (btn == ButtonId::UP && status.mode == AppMode::FLASHCARDS) {
          flashcardIndex++;
        } else if (btn == ButtonId::DOWN && status.mode == AppMode::FLASHCARDS) {
          if (flashcardIndex > 0) flashcardIndex--;
        }
        xSemaphoreGive(stateMutex);
      }
    }
    lastBtn = btn;

    if (now - lastBatMs >= 5000) {
      lastBatMs = now;
      float v = readBatteryVoltage();
      uint8_t pct = batteryPercentFromVoltage(v);
      if (xSemaphoreTake(stateMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
        status.batteryVolts = v;
        status.batteryPct = pct;
        xSemaphoreGive(stateMutex);
      }
    }

    if (now - lastTickMs >= 1000) {
      lastTickMs = now;
      if (timerSeconds > 0) timerSeconds--;
    }

    SystemStatus snap;
    int cardSnap;
    uint32_t timerSnap;
    if (xSemaphoreTake(stateMutex, pdMS_TO_TICKS(10)) == pdTRUE) {
      snap = status;
      cardSnap = flashcardIndex;
      timerSnap = timerSeconds;
      xSemaphoreGive(stateMutex);
      uiRender(snap, cardSnap, timerSnap);
    }

    vTaskDelay(pdMS_TO_TICKS(30));
  }
}

void setup() {
  Serial.begin(115200);
  stateMutex = xSemaphoreCreateMutex();

  audioInit();
  irInit();

  // Core 0: Wi-Fi ও OnStep TCP-UART ব্রিজ
  xTaskCreatePinnedToCore(taskNetAndBridge, "NetBridge", 6144, nullptr, 3, nullptr, 0);

  // Core 1: TFT চোখ/UI, বাটন ল্যাডার, ব্যাটারি ও মেমো কন্ট্রোল
  xTaskCreatePinnedToCore(taskUiAndInputs, "UiInput", 8192, nullptr, 2, nullptr, 1);
}

void loop() {
  vTaskDelay(pdMS_TO_TICKS(1000));
}
