// ui_events.h
//
// SquareLine-convention "custom code" file: widget->action wiring and
// any hand-written glue lives here, never in ui.c. This is also where
// this demo's live-value refresh timer is declared — it is UI-side
// code (it writes to lv_obj_t*s), but the *values* it displays always
// come from calls into src/app/, never from logic written in this file.

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

// Starts the periodic refresh timer that pulls sensor/stats/storage
// values from src/app/ and writes them into the widgets built in ui.c.
// Called once from ui_init().
void ui_events_init(void);

void ui_event_BtnResetPeaks(lv_event_t *e);
void ui_event_SliderBrightness(lv_event_t *e);

// Fires on LV_EVENT_CLICKED, same as any other button in this UI —
// the difference is this one only reaches LVGL's click detection via
// the CST816S touch indev registered in main.cpp, not the BOOT button.
// Handler itself just calls into app/boost_mode.h, exactly like
// ui_event_BtnResetPeaks calls into app/storage_nvs.h.
void ui_event_BtnBoost(lv_event_t *e);

#ifdef __cplusplus
} /* extern "C" */
#endif
