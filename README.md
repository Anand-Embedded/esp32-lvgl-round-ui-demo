# ESP32-S3 Round-Display LVGL UI Demo

A compiling LVGL + TFT_eSPI demo for a round display on ESP32-S3, built
to demonstrate the UI/application-logic separation pattern that comes
up constantly in round-display client jobs (Elecrow, Waveshare, and
similar boards) — plus, as of this update, capacitive-touch input
handling and a temperature hysteresis control loop, the two pieces the
original version didn't cover yet.

## What this is — and isn't

**Is:** a real, buildable LVGL 8.3.6 project — four screens, six
widget types (arc, label, button, slider/bar, and the touch-driven
button), a round-display-safe layout, a real CST816S capacitive touch
driver feeding LVGL's input device system, a standalone hysteresis
thermostat state machine, and a clean split between hand-written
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
| Display driver | TFT_eSPI 2.5.43, GC9A01 (240×240 round panel) |
| Touch controller | CST816S, via `fbiego/CST816S` — the best-documented Arduino/PlatformIO library for this IC, and the standard pairing on GC9A01 round touch modules |
| Nav input | BOOT button (GPIO0), debounced, cycles all four screens; touch reaches one widget (the Boost button) to prove the input path end-to-end |

## Structure

```
platformio.ini
include/
  lv_conf.h          — LVGL config, only the widgets actually used are enabled
  tft_setup.h         — TFT_eSPI driver/pin config for a GC9A01 round panel
  touch_setup.h       — CST816S pin config (I2C SDA/SCL + RST/IRQ)
ui/                — hand-written, SquareLine-convention UI layer
  ui.h / ui.c            — widget construction only, four screens
  ui_events.h / .c       — event handlers + the one timer that pulls
                            display values from src/app/ and writes
                            them into widgets (never the other way)
  ui_helpers.h / .c      — the small flag/state helpers SquareLine
                            generates for its interaction system
src/
  main.cpp          — composition root: TFT/LVGL init, tick source,
                       BOOT-button debounce, touch indev registration,
                       calls *_init() once
  app/               — application logic, zero LVGL includes
    sensor_sim.h/.cpp    — simulated device voltage/current/temperature
    stats.h/.cpp         — rolling average + z-score outlier rejection
    storage_nvs.h/.cpp   — peak-value persistence via ESP32 Preferences/NVS
    touch_input.h/.cpp   — CST816S driver wrapper: raw I2C polling,
                           edge tracking, last-known coordinates —
                           knows nothing about LVGL or screens
    climate_sim.h/.cpp   — simulated room-ambient temperature
    thermostat.h/.cpp    — hysteresis control loop (see below)
    boost_mode.h/.cpp    — touch-toggled override state + countdown
```

**The boundary that matters:** `ui/` never reads a sensor, opens NVS,
or talks to the touch controller directly — `ui_events.c` only calls
public functions in `src/app/*.h` to pull values, and its one
touch-related handler (`ui_event_BtnBoost`) is an ordinary
`LV_EVENT_CLICKED` callback on a normal `lv_btn`, the same pattern as
every other button in this UI. The actual CST816S I2C polling lives in
`src/app/touch_input.cpp`, which never includes `lvgl.h`. `main.cpp` is
the one place that bridges the two — it reads `touch_input_poll()` and
feeds the result into LVGL's input-device (`lv_indev`) system, the
same role it already plays for the display flush callback. `src/app/*`
overall never includes `lvgl.h` or touches an `lv_obj_t` — it's plain
data logic that would compile and run in a host-side unit test with
zero changes. This is the same pattern I'd use to keep a client's
already-tested sensor/comms/touch code untouched while iterating on
the UI layer.

## The hysteresis control loop

`src/app/thermostat.h/.cpp` is a two-setpoint deadband state machine:
heating turns **ON** when the temperature drops below 68°F, turns
**OFF** above 72°F, and does nothing in between. That deadband is the
point — a single-threshold thermostat would flip state on every noisy
sample sitting near the cutoff ("chatter"), which is hard on real
relay/contactor hardware. `thermostat.cpp` has zero Arduino or LVGL
dependency (only `<stdint.h>`/`<stdbool.h>`), so it would drop into a
host-side unit test against a known temperature sequence with no
changes — exactly how I'd want to validate control logic like this
before it ever drives a real heater.

## Screens

1. **Monitor** — live voltage (arc gauge, 0–20 V), current, temperature.
2. **Detail** — rolling averages, persisted peak values, outlier count.
3. **Settings** — reset-peaks button (writes to NVS), a brightness
   slider (UI-only in this demo — not wired to a real backlight PWM
   pin, called out in the code where it would connect).
4. **Climate** — thermostat state (HEATING/IDLE), simulated room
   temperature, the configured deadband, and a touch-driven **Boost
   Mode** button that flips an override state and starts a 60-second
   countdown (auto-clears itself, tapping again while active cancels
   it early).

BOOT button cycles Monitor → Detail → Settings → Climate → Monitor.
The Boost button on the Climate screen is the one widget reachable by
touch, to prove the touch input path end-to-end without claiming every
screen has been touch-optimized.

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
any file this repo owns.) The CST816S driver code and the LVGL
touch-indev wiring in `main.cpp` are real, compiling code — not a
stub — and the thermostat hysteresis logic is genuine control logic,
not a mock.

**Not verified — still simulated or unflashed:**
- **This has never been flashed to physical hardware.** No touch
  controller, no display, no MCU has actually run this code — the
  touch input path is compile-verified only, not touch-tested.
- The GC9A01 pinout (`include/tft_setup.h`) and the CST816S pinout
  (`include/touch_setup.h`) are both placeholders — real, unassigned
  ESP32-S3 GPIOs chosen to compile and stay clear of each other, not
  pins checked against any specific board's silkscreen.
- The room temperature the thermostat reacts to
  (`src/app/climate_sim.cpp`) is a simulated sine-wave-plus-noise
  signal, not a real sensor. The hysteresis *logic* reacting to it is
  real; the *input* to it is not.
- Timing on the N16R8 flash/PSRAM override in `platformio.ini` is
  likewise unverified against real N16R8 hardware.

All of the above are flagged inline in the source rather than
presented as confirmed.
