#include "input_manager.h"
#include "config.h"

void inputInit() {
  // ADC1 পিনে কোনো pull-up/pull-down সক্রিয় করা যাবে না
  pinMode(PIN_BTN_ADC, INPUT);
  pinMode(PIN_BAT_ADC, INPUT);
  analogReadResolution(12);
}

ButtonId readResistorLadderButton() {
  uint32_t sum = 0;
  for (int i = 0; i < 4; i++) {
    sum += analogRead(PIN_BTN_ADC);
  }
  int raw = sum / 4;

  // তোমার রেজিস্টর ল্যাডারের বাস্তব মান অনুযায়ী থ্রেশহোল্ড ক্যালিব্রেট করে নেবে
  if (raw > 3850) return ButtonId::NONE;
  if (raw < 300)  return ButtonId::SELECT;
  if (raw < 950)  return ButtonId::LEFT;
  if (raw < 1650) return ButtonId::UP;
  if (raw < 2350) return ButtonId::RIGHT;
  if (raw < 3050) return ButtonId::DOWN;
  return ButtonId::NONE;
}

float readBatteryVoltage() {
  uint32_t sum = 0;
  for (int i = 0; i < 8; i++) {
    sum += analogRead(PIN_BAT_ADC);
  }
  float vPin = ((sum / 8.0f) / ADC_MAX_VAL) * BAT_VREF;
  return vPin * BAT_DIV_RATIO;
}

uint8_t batteryPercentFromVoltage(float v) {
  if (v <= 3.30f) return 0;
  if (v >= 4.20f) return 100;
  return (uint8_t)(((v - 3.30f) / (4.20f - 3.30f)) * 100.0f);
}
