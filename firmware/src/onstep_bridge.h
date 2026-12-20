#pragma once
#include <Arduino.h>

void onstepBridgeInit();
void onstepBridgeSetEnabled(bool enabled);
bool onstepBridgeIsEnabled();
bool onstepBridgeHasClient();
void onstepBridgePoll();
void onstepBridgeSendCommand(const char* cmd);
