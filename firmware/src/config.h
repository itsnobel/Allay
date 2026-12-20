#pragma once

// --- Display & SD (SPI) ---
#define TFT_CS     10
#define TFT_DC     14
#define TFT_RST    21
#define TOUCH_CS   15
#define SD_CS      16

// --- Audio (I2S) ---
#define I2S_MIC_SCK   7
#define I2S_MIC_WS    8
#define I2S_MIC_SD    9

#define I2S_DAC_BCK   4
#define I2S_DAC_LRCK  5
#define I2S_DAC_DIN   6

// --- Controls & Sensors (NO internal pull-up on ADC1 pins!) ---
#define PIN_BTN_ADC   2   // 5-button resistor ladder
#define PIN_BAT_ADC   1   // 100k/100k voltage divider
#define PIN_IR_TX     38  // Dual 3-pin IR transmitters

// --- STM32F411 OnStep 3.3V UART Bridge (GND shared only) ---
#define ONSTEP_TX_PIN 43
#define ONSTEP_RX_PIN 44
#define ONSTEP_BAUD   115200
#define ONSTEP_PORT   9999

// --- Battery Divider ---
#define BAT_DIV_RATIO 2.0f
#define BAT_VREF      3.3f
#define ADC_MAX_VAL   4095.0f
