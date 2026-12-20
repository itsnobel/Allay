// src/ui_manager.h
#pragma once
#include "types.h"

void uiInit();
void uiRender(const SystemStatus& status, int flashcardIndex, uint32_t timerSeconds);
