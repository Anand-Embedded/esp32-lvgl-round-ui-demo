// ui_helpers.h
//
// Small utility layer SquareLine Studio exports alongside ui.c to back
// its interaction system (flag/state toggles wired from the editor's
// "Actions" panel). Reproduced by hand, trimmed to the two helpers
// this demo actually uses, to keep the same shape a reviewer would
// recognize from a real SquareLine export.

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

#include "lvgl.h"

// Adds or removes an lv_obj flag (e.g. LV_OBJ_FLAG_HIDDEN) depending
// on `enable`. Matches the signature SquareLine generates for its
// "Set Flag" action.
void _ui_flag_modify(lv_obj_t *target, lv_obj_flag_t flag, bool enable);

// Adds or removes an lv_obj state (e.g. LV_STATE_DISABLED) depending
// on `enable`. Matches SquareLine's "Set State" action.
void _ui_state_modify(lv_obj_t *target, lv_state_t state, bool enable);

#ifdef __cplusplus
} /* extern "C" */
#endif
