# ESP32-S3 Round-Display LVGL UI Demo

A compiling LVGL + TFT_eSPI demo for a round display on ESP32-S3, built
to demonstrate the UI/application-logic separation pattern that comes
up constantly in round-display client jobs (Elecrow, Waveshare, and
similar boards).

## What this is — and isn't

**Is:** a real, buildable LVGL 8.3.6 project — three screens, five
widget types (arc, label, button, slider, and the bar it's built on),
a round-display-safe layout, and a clean split between hand-written
"SquareLine-convention" UI code and independent application logic.

**Isn't:** a SquareLine Studio export. Nothing here was produced by
the SquareLine Studio tool — I don't have a license for it yet. The
`ui/` folder is **hand-written to match SquareLine's generated-code
convention** (`ui.c` / `ui.h` / `ui_events.c` / `ui_events.h` /
`ui_helpers.c` / `ui_helpers.h`, `extern lv_obj_t*` per widget, a
`ui_<Screen>_screen_init()` per screen) because that separation
discipline — and being able to talk through it — is what client jobs
in this space actually ask about. Every file that mirrors the
convention says so at the top.

## Stack

| | |
|---|---|
| MCU | ESP32-S3 |
| Framework | Arduino (PlatformIO) |
| Board id | `esp32-s3-devkitc-1` (closest stock PlatformIO board — see [platformio.ini](platformio.ini) for the N16R8 flash/PSRAM overrides; there is no N16R8-specific board entry in the public index) |
| Display | LVGL 8.3.6, pinned exactly |
| Driver | TFT_eSPI 2.5.43, GC9A01 (240×240 round panel) |
| Nav input | BOOT button (GPIO0), debounced — no touch controller wired |

## Structure

```
platformio.ini
include/
  lv_conf.h       — LVGL config, only the widgets actually used are enabled
  tft_setup.h      — TFT_eSPI driver/pin config for a GC9A01 round panel
ui/                — hand-written, SquareLine-convention UI layer
  ui.h / ui.c            — widget construction only, three screens
  ui_events.h / .c       — event handlers + the one timer that pulls
                            display values from src/app/ and writes
                            them into widgets (never the other way)
  ui_helpers.h / .c      — the small flag/state helpers SquareLine
                            generates for its interaction system
src/
  main.cpp          — composition root: TFT/LVGL init, tick source,
                       BOOT-button debounce, calls *_init() once
  app/               — application logic, zero LVGL includes
    sensor_sim.h/.cpp    — simulated voltage/current/temperature
    stats.h/.cpp         — rolling average + z-score outlier rejection
    storage_nvs.h/.cpp   — peak-value persistence via ESP32 Preferences/NVS
```

**The boundary that matters:** `ui/` never reads a sensor or opens
NVS — `ui_events.c` only calls the public functions in `src/app/*.h`
to pull values and write them into existing widgets. `src/app/*` never
includes `lvgl.h` or touches an `lv_obj_t` — it's plain data logic that
would compile and run in a host-side unit test with zero changes. This
is the same pattern I'd use to keep a client's already-tested
sensor/comms code untouched while iterating on the UI layer.

## Screens

1. **Monitor** — live voltage (arc gauge, 0–20 V), current, temperature.
2. **Detail** — rolling averages, persisted peak values, outlier count.
3. **Settings** — reset-peaks button (writes to NVS), a brightness
   slider (UI-only in this demo — not wired to a real backlight PWM
   pin, called out in the code where it would connect).

BOOT button cycles Monitor → Detail → Settings → Monitor.

## Building

```bash
pio run
```

Upload (needs real hardware, not verified — see below):

```bash
pio run -t upload
```

## What's verified vs. not

**Verified:** `pio run` builds clean for `esp32-s3-devkitc1-n16r8` —
zero warnings from any file in `ui/`, `src/`, or `include/`. (The only
compiler warnings anywhere in the build are six pre-existing
`-Wdiscarded-qualifiers` warnings inside vendored LVGL 8.3.6 library
source itself — `lv_obj.c`, `lv_tabview.c`, `lv_checkbox.c` — not in
any file this repo owns.)

**Not verified:** this has never been flashed to physical hardware.
The GC9A01 pinout in `include/tft_setup.h` is a placeholder — real,
unassigned ESP32-S3 GPIOs chosen to compile, not pins checked against
any specific board's silkscreen. Timing on the N16R8 flash/PSRAM
override in `platformio.ini` is likewise unverified against real
N16R8 hardware. Both are flagged inline in the source rather than
presented as confirmed.
