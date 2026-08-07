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

#ifdef __cplusplus
} /* extern "C" */
#endif
