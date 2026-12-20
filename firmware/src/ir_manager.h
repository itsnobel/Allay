// src/ir_manager.h
#pragma once
#include <stdint.h>

void irInit();
void irSendNec(uint16_t address, uint8_t command);
