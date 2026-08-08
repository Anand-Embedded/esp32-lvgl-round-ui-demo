// ui.c — widget construction only.
//
// Hand-authored to mirror the SquareLine Studio generated-code
// convention (see ui.h for the full disclaimer). Every object created
// here is a pure LVGL widget: no sensor reads, no averaging, no NVS
// calls. Values start at placeholder text/zero and are only ever
// written to by ui_events.c's refresh timer, which pulls real numbers
// from src/app/.
//
// Layout is deliberately built for a 240x240 *round* panel: nothing
// meaningful sits outside a ~100px-radius circle around the screen
// center, since corners are physically clipped on a round module.

#include "ui.h"
#include "ui_events.h"
#include "ui_helpers.h"

lv_obj_t *ui_ScreenMonitor;
lv_obj_t *ui_ArcVoltage;
lv_obj_t *ui_LabelVoltageValue;
lv_obj_t *ui_LabelCurrentValue;
lv_obj_t *ui_LabelTemperatureValue;
lv_obj_t *ui_LabelOutlierBadge;
lv_obj_t *ui_LabelMonitorHint;

lv_obj_t *ui_ScreenDetail;
lv_obj_t *ui_LabelAvgVoltage;
lv_obj_t *ui_LabelAvgCurrent;
lv_obj_t *ui_LabelAvgTemperature;
lv_obj_t *ui_LabelPeakVoltage;
lv_obj_t *ui_LabelPeakCurrent;
lv_obj_t *ui_LabelPeakTemperature;
lv_obj_t *ui_LabelOutlierCount;

lv_obj_t *ui_ScreenSettings;
lv_obj_t *ui_BtnResetPeaks;
lv_obj_t *ui_BtnResetPeaksLabel;
lv_obj_t *ui_SliderBrightness;
lv_obj_t *ui_LabelBrightnessValue;
lv_obj_t *ui_LabelSettingsStatus;

lv_obj_t *ui_ScreenClimate;
lv_obj_t *ui_LabelThermostatState;
lv_obj_t *ui_LabelRoomTemp;
lv_obj_t *ui_LabelDeadband;
lv_obj_t *ui_BtnBoost;
lv_obj_t *ui_BtnBoostLabel;
lv_obj_t *ui_LabelBoostStatus;

lv_obj_t *ui_screens[4];

static lv_style_t style_screen_bg;
static lv_style_t style_value_label;
static lv_style_t style_caption_label;
static lv_style_t style_hint_label;
static bool styles_initialized = false;

static void init_shared_styles(void) {
    if (styles_initialized) return;
    styles_initialized = true;

    lv_style_init(&style_screen_bg);
    lv_style_set_bg_color(&style_screen_bg, lv_color_hex(0x101418));
    lv_style_set_bg_opa(&style_screen_bg, LV_OPA_COVER);
    lv_style_set_border_width(&style_screen_bg, 0);
    lv_style_set_pad_all(&style_screen_bg, 0);

    lv_style_init(&style_value_label);
    lv_style_set_text_color(&style_value_label, lv_color_hex(0xE8F0FF));
    lv_style_set_text_font(&style_value_label, &lv_font_montserrat_22);

    lv_style_init(&style_caption_label);
    lv_style_set_text_color(&style_caption_label, lv_color_hex(0x8FA3BF));
    lv_style_set_text_font(&style_caption_label, &lv_font_montserrat_12);

    lv_style_init(&style_hint_label);
    lv_style_set_text_color(&style_hint_label, lv_color_hex(0x4C5A6B));
    lv_style_set_text_font(&style_hint_label, &lv_font_montserrat_12);
}

static lv_obj_t *make_screen(void) {
    lv_obj_t *scr = lv_obj_create(NULL);
    lv_obj_add_style(scr, &style_screen_bg, 0);
    lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);
    return scr;
}

static lv_obj_t *make_caption(lv_obj_t *parent, const char *text) {
    lv_obj_t *lbl = lv_label_create(parent);
    lv_obj_add_style(lbl, &style_caption_label, 0);
    lv_label_set_text(lbl, text);
    return lbl;
}

void ui_ScreenMonitor_screen_init(void) {
    ui_ScreenMonitor = make_screen();

    // Arc sweeps 0-20.0V (scaled x10 for LVGL's integer range) and
    // fills the top of the circular safe area.
    ui_ArcVoltage = lv_arc_create(ui_ScreenMonitor);
    lv_obj_set_size(ui_ArcVoltage, 190, 190);
    lv_arc_set_rotation(ui_ArcVoltage, 135);
    lv_arc_set_bg_angles(ui_ArcVoltage, 0, 270);
    lv_arc_set_range(ui_ArcVoltage, 0, 200); // x10 -> 0.0-20.0 V
    lv_arc_set_value(ui_ArcVoltage, 0);
    lv_obj_remove_style(ui_ArcVoltage, NULL, LV_PART_KNOB);
    lv_obj_clear_flag(ui_ArcVoltage, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_color(ui_ArcVoltage, lv_color_hex(0x2A3540), LV_PART_MAIN);
    lv_obj_set_style_arc_color(ui_ArcVoltage, lv_color_hex(0x4FC3F7), LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(ui_ArcVoltage, 10, LV_PART_MAIN);
    lv_obj_set_style_arc_width(ui_ArcVoltage, 10, LV_PART_INDICATOR);
    lv_obj_align(ui_ArcVoltage, LV_ALIGN_CENTER, 0, 0);

    ui_LabelVoltageValue = lv_label_create(ui_ScreenMonitor);
    lv_obj_add_style(ui_LabelVoltageValue, &style_value_label, 0);
    lv_label_set_text(ui_LabelVoltageValue, "--.- V");
    lv_obj_align(ui_LabelVoltageValue, LV_ALIGN_CENTER, 0, -16);

    ui_LabelCurrentValue = lv_label_create(ui_ScreenMonitor);
    lv_obj_add_style(ui_LabelCurrentValue, &style_caption_label, 0);
    lv_label_set_text(ui_LabelCurrentValue, "-.-- A");
    lv_obj_align(ui_LabelCurrentValue, LV_ALIGN_CENTER, -38, 14);

    ui_LabelTemperatureValue = lv_label_create(ui_ScreenMonitor);
    lv_obj_add_style(ui_LabelTemperatureValue, &style_caption_label, 0);
    lv_label_set_text(ui_LabelTemperatureValue, "--.- C");
    lv_obj_align(ui_LabelTemperatureValue, LV_ALIGN_CENTER, 38, 14);

    ui_LabelOutlierBadge = lv_label_create(ui_ScreenMonitor);
    lv_obj_set_style_text_color(ui_LabelOutlierBadge, lv_color_hex(0xFF6B6B), 0);
    lv_obj_set_style_text_font(ui_LabelOutlierBadge, &lv_font_montserrat_12, 0);
    lv_label_set_text(ui_LabelOutlierBadge, "");
    lv_obj_align(ui_LabelOutlierBadge, LV_ALIGN_CENTER, 0, 40);

    ui_LabelMonitorHint = make_caption(ui_ScreenMonitor, "BOOT: next screen");
    lv_obj_add_style(ui_LabelMonitorHint, &style_hint_label, 0);
    lv_obj_align(ui_LabelMonitorHint, LV_ALIGN_BOTTOM_MID, 0, -14);
}

void ui_ScreenDetail_screen_init(void) {
    ui_ScreenDetail = make_screen();

    lv_obj_t *title = lv_label_create(ui_ScreenDetail);
    lv_obj_add_style(title, &style_value_label, 0);
    lv_label_set_text(title, "Session Detail");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 38);

    ui_LabelAvgVoltage = lv_label_create(ui_ScreenDetail);
    lv_obj_add_style(ui_LabelAvgVoltage, &style_caption_label, 0);
    lv_label_set_text(ui_LabelAvgVoltage, "avg V: --.-");
    lv_obj_align(ui_LabelAvgVoltage, LV_ALIGN_CENTER, 0, -34);

    ui_LabelAvgCurrent = lv_label_create(ui_ScreenDetail);
    lv_obj_add_style(ui_LabelAvgCurrent, &style_caption_label, 0);
    lv_label_set_text(ui_LabelAvgCurrent, "avg A: -.--");
    lv_obj_align(ui_LabelAvgCurrent, LV_ALIGN_CENTER, 0, -14);

    ui_LabelAvgTemperature = lv_label_create(ui_ScreenDetail);
    lv_obj_add_style(ui_LabelAvgTemperature, &style_caption_label, 0);
    lv_label_set_text(ui_LabelAvgTemperature, "avg C: --.-");
    lv_obj_align(ui_LabelAvgTemperature, LV_ALIGN_CENTER, 0, 6);

    ui_LabelPeakVoltage = lv_label_create(ui_ScreenDetail);
    lv_obj_add_style(ui_LabelPeakVoltage, &style_caption_label, 0);
    lv_label_set_text(ui_LabelPeakVoltage, "peak V: --.-");
    lv_obj_align(ui_LabelPeakVoltage, LV_ALIGN_CENTER, 0, 30);

    ui_LabelPeakCurrent = lv_label_create(ui_ScreenDetail);
    lv_obj_add_style(ui_LabelPeakCurrent, &style_caption_label, 0);
    lv_label_set_text(ui_LabelPeakCurrent, "peak A: -.--");
    lv_obj_align(ui_LabelPeakCurrent, LV_ALIGN_CENTER, 0, 50);

    ui_LabelPeakTemperature = lv_label_create(ui_ScreenDetail);
    lv_obj_add_style(ui_LabelPeakTemperature, &style_caption_label, 0);
    lv_label_set_text(ui_LabelPeakTemperature, "peak C: --.-");
    lv_obj_align(ui_LabelPeakTemperature, LV_ALIGN_CENTER, 0, 70);

    ui_LabelOutlierCount = lv_label_create(ui_ScreenDetail);
    lv_obj_set_style_text_color(ui_LabelOutlierCount, lv_color_hex(0xFF6B6B), 0);
    lv_obj_set_style_text_font(ui_LabelOutlierCount, &lv_font_montserrat_12, 0);
    lv_label_set_text(ui_LabelOutlierCount, "outliers: 0");
    lv_obj_align(ui_LabelOutlierCount, LV_ALIGN_BOTTOM_MID, 0, -34);

    lv_obj_t *hint = make_caption(ui_ScreenDetail, "BOOT: next screen");
    lv_obj_add_style(hint, &style_hint_label, 0);
    lv_obj_align(hint, LV_ALIGN_BOTTOM_MID, 0, -14);
}

void ui_ScreenSettings_screen_init(void) {
    ui_ScreenSettings = make_screen();

    lv_obj_t *title = lv_label_create(ui_ScreenSettings);
    lv_obj_add_style(title, &style_value_label, 0);
    lv_label_set_text(title, "Settings");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 38);

    ui_BtnResetPeaks = lv_btn_create(ui_ScreenSettings);
    lv_obj_set_size(ui_BtnResetPeaks, 130, 40);
    lv_obj_align(ui_BtnResetPeaks, LV_ALIGN_CENTER, 0, -30);
    lv_obj_set_style_bg_color(ui_BtnResetPeaks, lv_color_hex(0x2A3540), 0);
    lv_obj_set_style_radius(ui_BtnResetPeaks, 20, 0);
    lv_obj_add_event_cb(ui_BtnResetPeaks, ui_event_BtnResetPeaks, LV_EVENT_CLICKED, NULL);

    ui_BtnResetPeaksLabel = lv_label_create(ui_BtnResetPeaks);
    lv_label_set_text(ui_BtnResetPeaksLabel, "Reset Peaks");
    lv_obj_center(ui_BtnResetPeaksLabel);

    // Display-brightness slider. Demo-only: it updates the label live
    // but is not wired to a real backlight PWM pin (see README).
    ui_SliderBrightness = lv_slider_create(ui_ScreenSettings);
    lv_obj_set_size(ui_SliderBrightness, 130, 10);
    lv_slider_set_range(ui_SliderBrightness, 10, 100);
    lv_slider_set_value(ui_SliderBrightness, 80, LV_ANIM_OFF);
    lv_obj_align(ui_SliderBrightness, LV_ALIGN_CENTER, 0, 18);
    lv_obj_add_event_cb(ui_SliderBrightness, ui_event_SliderBrightness, LV_EVENT_VALUE_CHANGED, NULL);

    ui_LabelBrightnessValue = lv_label_create(ui_ScreenSettings);
    lv_obj_add_style(ui_LabelBrightnessValue, &style_caption_label, 0);
    lv_label_set_text(ui_LabelBrightnessValue, "brightness: 80%");
    lv_obj_align(ui_LabelBrightnessValue, LV_ALIGN_CENTER, 0, 34);

    ui_LabelSettingsStatus = lv_label_create(ui_ScreenSettings);
    lv_obj_add_style(ui_LabelSettingsStatus, &style_hint_label, 0);
    lv_label_set_text(ui_LabelSettingsStatus, "BOOT: next screen");
    lv_obj_align(ui_LabelSettingsStatus, LV_ALIGN_BOTTOM_MID, 0, -14);
}

void ui_ScreenClimate_screen_init(void) {
    ui_ScreenClimate = make_screen();

    lv_obj_t *title = lv_label_create(ui_ScreenClimate);
    lv_obj_add_style(title, &style_value_label, 0);
    lv_label_set_text(title, "Climate");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 34);

    ui_LabelThermostatState = lv_label_create(ui_ScreenClimate);
    lv_obj_set_style_text_color(ui_LabelThermostatState, lv_color_hex(0x4FC3F7), 0);
    lv_obj_set_style_text_font(ui_LabelThermostatState, &lv_font_montserrat_22, 0);
    lv_label_set_text(ui_LabelThermostatState, "IDLE");
    lv_obj_align(ui_LabelThermostatState, LV_ALIGN_CENTER, 0, -56);

    ui_LabelRoomTemp = lv_label_create(ui_ScreenClimate);
    lv_obj_add_style(ui_LabelRoomTemp, &style_caption_label, 0);
    lv_label_set_text(ui_LabelRoomTemp, "room: --.- F");
    lv_obj_align(ui_LabelRoomTemp, LV_ALIGN_CENTER, 0, -30);

    ui_LabelDeadband = lv_label_create(ui_ScreenClimate);
    lv_obj_add_style(ui_LabelDeadband, &style_hint_label, 0);
    lv_label_set_text(ui_LabelDeadband, "on <68F  off >72F");
    lv_obj_align(ui_LabelDeadband, LV_ALIGN_CENTER, 0, -12);

    // Boost button is the touch-driven widget: the CST816S touch
    // controller feeds LVGL's input device (see main.cpp), and this
    // is an ordinary lv_btn responding to LV_EVENT_CLICKED like any
    // other button in this UI — the BOOT-button-driven ui_next_screen
    // still works everywhere else, touch only needs to reach this one
    // widget to prove out.
    ui_BtnBoost = lv_btn_create(ui_ScreenClimate);
    lv_obj_set_size(ui_BtnBoost, 130, 40);
    lv_obj_align(ui_BtnBoost, LV_ALIGN_CENTER, 0, 20);
    lv_obj_set_style_bg_color(ui_BtnBoost, lv_color_hex(0x2A3540), 0);
    lv_obj_set_style_radius(ui_BtnBoost, 20, 0);
    lv_obj_add_event_cb(ui_BtnBoost, ui_event_BtnBoost, LV_EVENT_CLICKED, NULL);

    ui_BtnBoostLabel = lv_label_create(ui_BtnBoost);
    lv_label_set_text(ui_BtnBoostLabel, "Boost Mode");
    lv_obj_center(ui_BtnBoostLabel);

    ui_LabelBoostStatus = lv_label_create(ui_ScreenClimate);
    lv_obj_add_style(ui_LabelBoostStatus, &style_caption_label, 0);
    lv_label_set_text(ui_LabelBoostStatus, "boost: off");
    lv_obj_align(ui_LabelBoostStatus, LV_ALIGN_CENTER, 0, 52);

    lv_obj_t *hint = make_caption(ui_ScreenClimate, "BOOT: next screen");
    lv_obj_add_style(hint, &style_hint_label, 0);
    lv_obj_align(hint, LV_ALIGN_BOTTOM_MID, 0, -14);
}

void ui_init(void) {
    init_shared_styles();

    ui_ScreenMonitor_screen_init();
    ui_ScreenDetail_screen_init();
    ui_ScreenSettings_screen_init();
    ui_ScreenClimate_screen_init();

    ui_screens[0] = ui_ScreenMonitor;
    ui_screens[1] = ui_ScreenDetail;
    ui_screens[2] = ui_ScreenSettings;
    ui_screens[3] = ui_ScreenClimate;

    lv_scr_load(ui_ScreenMonitor);

    ui_events_init();
}

void ui_next_screen(void) {
    static uint8_t current = 0;
    current = (current + 1) % 4;
    lv_scr_load_anim(ui_screens[current], LV_SCR_LOAD_ANIM_MOVE_LEFT, 180, 0, false);
}
