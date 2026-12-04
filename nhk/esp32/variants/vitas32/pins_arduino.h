// Vitas32 (NightHawk Robotics) - ESP32-S3 N8R8
// Based on the esp32 core 3.3.10 "esp32s3" variant.
#ifndef Pins_Arduino_h
#define Pins_Arduino_h

#include <stdint.h>
#include "soc/soc_caps.h"

#define USB_VID 0x303a
#define USB_PID 0x1001
#define USB_MANUFACTURER "NightHawk Robotics"
#define USB_PRODUCT      "Vitas32"

// No on-board LED: GPIO 48 is servo 5 on Vitas32, so LED_BUILTIN / RGB_BUILTIN are not defined.

static const uint8_t TX = 43;
static const uint8_t RX = 44;

// I2C defaults match the OLED connector, so Wire.begin() just works.
static const uint8_t SDA = 10;
static const uint8_t SCL = 21;

// SPI (shares GPIO 10-13 with OLED SDA / motors 1-2; only use if those are free)
static const uint8_t SS = 10;
static const uint8_t MOSI = 11;
static const uint8_t MISO = 13;
static const uint8_t SCK = 12;

static const uint8_t A0 = 1;
static const uint8_t A1 = 2;
static const uint8_t A2 = 3;
static const uint8_t A3 = 4;
static const uint8_t A4 = 5;
static const uint8_t A5 = 6;
static const uint8_t A6 = 7;
static const uint8_t A7 = 8;
static const uint8_t A8 = 9;
static const uint8_t A9 = 10;
static const uint8_t A10 = 11;
static const uint8_t A11 = 12;
static const uint8_t A12 = 13;
static const uint8_t A13 = 14;
static const uint8_t A14 = 15;
static const uint8_t A15 = 16;
static const uint8_t A16 = 17;
static const uint8_t A17 = 18;
static const uint8_t A18 = 19;
static const uint8_t A19 = 20;

static const uint8_t T1 = 1;
static const uint8_t T2 = 2;
static const uint8_t T3 = 3;
static const uint8_t T4 = 4;
static const uint8_t T5 = 5;
static const uint8_t T6 = 6;
static const uint8_t T7 = 7;
static const uint8_t T8 = 8;
static const uint8_t T9 = 9;
static const uint8_t T10 = 10;
static const uint8_t T11 = 11;
static const uint8_t T12 = 12;
static const uint8_t T13 = 13;
static const uint8_t T14 = 14;

// Vitas32 board connectors (same as the pin tables in vitas32.h)
#define VITAS32_BOARD    1
#define VITAS32_SW_A     0     // BOOT button, active LOW
#define VITAS32_OLED_SDA 10
#define VITAS32_OLED_SCL 21

#endif /* Pins_Arduino_h */
