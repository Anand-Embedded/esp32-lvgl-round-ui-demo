/*
 * touch_setup.h — CST816S capacitive touch controller pin config.
 *
 * PLACEHOLDER PINOUT, same caveat as tft_setup.h: unassigned,
 * non-strapping ESP32-S3 GPIOs chosen to compile and stay clear of the
 * SPI pins already claimed for the GC9A01 panel — NOT checked against
 * any specific vendor board's silkscreen. CST816S is I2C (SDA/SCL) +
 * RST + IRQ, the standard pairing for GC9A01 round modules that
 * include touch (e.g. Waveshare ESP32-S3-Touch-LCD-1.28).
 */

#pragma once

#define TOUCH_SDA_PIN   17
#define TOUCH_SCL_PIN   18
#define TOUCH_RST_PIN   16
#define TOUCH_IRQ_PIN   15
