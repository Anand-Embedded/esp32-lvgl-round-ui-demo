/*
 * tft_setup.h — TFT_eSPI hardware config for a GC9A01 round SPI panel
 * on ESP32-S3, e.g. the 1.28" round modules used on Waveshare/Elecrow
 * ESP32-S3 boards.
 *
 * PLACEHOLDER PINOUT. These are unassigned, non-strapping ESP32-S3
 * GPIOs chosen to compile cleanly and be a sane starting point — they
 * have NOT been checked against any specific vendor board's silkscreen.
 * Swap them for the real wiring before this ever touches hardware.
 */

#define USER_SETUP_INFO "ESP32-S3 round GC9A01 demo"

#define GC9A01_DRIVER

#define TFT_WIDTH   240
#define TFT_HEIGHT  240

#define TFT_MISO   -1      // GC9A01 is write-only from the MCU's side
#define TFT_MOSI   11
#define TFT_SCLK   12
#define TFT_CS     10
#define TFT_DC      9
#define TFT_RST     8
#define TFT_BL      7      // backlight, PWM-capable pin for brightness control

#define TOUCH_CS   -1      // no touch driver wired — nav is via the BOOT button

#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_FONT7
#define LOAD_FONT8
#define LOAD_GFXFF
#define SMOOTH_FONT

#define SPI_FREQUENCY       40000000
#define SPI_READ_FREQUENCY  20000000
