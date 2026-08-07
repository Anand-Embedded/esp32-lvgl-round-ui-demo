#include "ui_helpers.h"

void _ui_flag_modify(lv_obj_t *target, lv_obj_flag_t flag, bool enable) {
    if (enable) {
        lv_obj_add_flag(target, flag);
    } else {
        lv_obj_clear_flag(target, flag);
    }
}

void _ui_state_modify(lv_obj_t *target, lv_state_t state, bool enable) {
    if (enable) {
        lv_obj_add_state(target, state);
    } else {
        lv_obj_clear_state(target, state);
    }
}
