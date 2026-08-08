#pragma once
// Thin wrapper around the CST816S capacitive touch driver (fbiego's
// CST816S library — the best-documented Arduino/PlatformIO library
// for the CST816 family, and the standard pairing for GC9A01 round
// panels that include touch, e.g. Waveshare's ESP32-S3-Touch-LCD-1.28).
//
// This module owns raw touch I/O only: I2C polling, edge tracking,
// last-known coordinates. It knows nothing about LVGL or screens —
// main.cpp is the one place that turns a touch_sample_t into an LVGL
// indev read, exactly the same role it already plays for the display
// flush callback. Widget-level tap handling (what a tap on a specific
// button *means*) lives in ui_events.c, same as the physical-button
// pattern already in this repo.

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    bool pressed;
    int16_t x;
    int16_t y;
} touch_sample_t;

// Call once from setup(), after Wire-capable pins are free to claim.
void touch_input_init(void);

// Non-blocking. Returns the current press state and last-known
// coordinates every call — CST816S only reports on Down/Up edges, so
// this holds "pressed" steady between edges the way a polled digital
// input would, which is what LVGL's indev read_cb contract expects.
touch_sample_t touch_input_poll(void);

#ifdef __cplusplus
} /* extern "C" */
#endif
