// ui.h
//
// Hand-authored to match the file/naming convention SquareLine Studio
// exports (ui.h / ui.c / ui_events.h / ui_events.c / ui_helpers.h /
// ui_helpers.c, extern lv_obj_t* per widget, ui_<Screen>_screen_init()
// per screen, a single ui_init() entry point). This is NOT output from
// SquareLine Studio itself — no license/export tool was used — it is
// written by hand to demonstrate the same separation discipline SLS
// projects rely on: this file only ever declares/builds widgets. It
// never contains sensor reads, averaging, or storage calls — see
// ui_events.c for where live values get pulled in, and src/app/ for
// where they actually come from.

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

// ---- Screen: Monitor (live values) -----------------------------------
extern lv_obj_t *ui_ScreenMonitor;
extern lv_obj_t *ui_ArcVoltage;
extern lv_obj_t *ui_LabelVoltageValue;
extern lv_obj_t *ui_LabelCurrentValue;
extern lv_obj_t *ui_LabelTemperatureValue;
extern lv_obj_t *ui_LabelOutlierBadge;
extern lv_obj_t *ui_LabelMonitorHint;

void ui_ScreenMonitor_screen_init(void);

// ---- Screen: Detail (averages + peaks) --------------------------------
extern lv_obj_t *ui_ScreenDetail;
extern lv_obj_t *ui_LabelAvgVoltage;
extern lv_obj_t *ui_LabelAvgCurrent;
extern lv_obj_t *ui_LabelAvgTemperature;
extern lv_obj_t *ui_LabelPeakVoltage;
extern lv_obj_t *ui_LabelPeakCurrent;
extern lv_obj_t *ui_LabelPeakTemperature;
extern lv_obj_t *ui_LabelOutlierCount;

void ui_ScreenDetail_screen_init(void);

// ---- Screen: Settings ---------------------------------------------------
extern lv_obj_t *ui_ScreenSettings;
extern lv_obj_t *ui_BtnResetPeaks;
extern lv_obj_t *ui_BtnResetPeaksLabel;
extern lv_obj_t *ui_SliderBrightness;
extern lv_obj_t *ui_LabelBrightnessValue;
extern lv_obj_t *ui_LabelSettingsStatus;

void ui_ScreenSettings_screen_init(void);

// ---- Screen: Climate (thermostat + touch-driven Boost Mode) -----------
extern lv_obj_t *ui_ScreenClimate;
extern lv_obj_t *ui_LabelThermostatState;
extern lv_obj_t *ui_LabelRoomTemp;
extern lv_obj_t *ui_LabelDeadband;
extern lv_obj_t *ui_BtnBoost;
extern lv_obj_t *ui_BtnBoostLabel;
extern lv_obj_t *ui_LabelBoostStatus;

void ui_ScreenClimate_screen_init(void);

// ---- Shared ---------------------------------------------------------
extern lv_obj_t *ui_screens[4];

// Builds all screens (called once from setup()) and loads the Monitor
// screen. Does not start any timers itself — see ui_events_init().
void ui_init(void);

// Cycles Monitor -> Detail -> Settings -> Climate -> Monitor with a
// slide transition. Wired to the physical BOOT-button handler in
// main.cpp.
void ui_next_screen(void);

#ifdef __cplusplus
} /* extern "C" */
#endif
