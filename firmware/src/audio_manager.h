// src/audio_manager.h
#pragma once
#include <Arduino.h>

void audioInit();
bool audioStartMemo(const char* path);
void audioStopMemo();
bool audioPlayFile(const char* path);
