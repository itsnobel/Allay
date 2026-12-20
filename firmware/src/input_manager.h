#pragma once
#include "types.h"

void inputInit();
ButtonId readResistorLadderButton();
float readBatteryVoltage();
uint8_t batteryPercentFromVoltage(float v);
