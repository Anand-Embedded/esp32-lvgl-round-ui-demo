// ui_events.c
//
// The one place in ui/ that is allowed to call into src/app/. Widget
// *construction* stays in ui.c; this file only ever reads values back
// out of the app layer and writes them into existing widgets — it
// never creates screens or decides layout.
//
// This file is plain C (matching the SquareLine convention), and the
// app modules it calls are implemented in C++; see the extern "C"
// guards in src/app/*.h for why that link works cleanly.

#include "ui.h"
#include "ui_events.h"

#include "sensor_sim.h"
#include "stats.h"
#include "storage_nvs.h"
#include "climate_sim.h"
#include "thermostat.h"
#include "boost_mode.h"

#include <stdio.h>

#define REFRESH_PERIOD_MS 400

static void format_labels_from_reading(const sensor_reading_t *r) {
    char buf[24];

    snprintf(buf, sizeof(buf), "%.1f V", (double)r->voltage_v);
    lv_label_set_text(ui_LabelVoltageValue, buf);
    lv_arc_set_value(ui_ArcVoltage, (int16_t)(r->voltage_v * 10.0f));

    snprintf(buf, sizeof(buf), "%.2f A", (double)r->current_a);
    lv_label_set_text(ui_LabelCurrentValue, buf);

    snprintf(buf, sizeof(buf), "%.1f C", (double)r->temperature_c);
    lv_label_set_text(ui_LabelTemperatureValue, buf);
}

static void format_labels_from_stats(const stats_snapshot_t *s, const peak_values_t *p) {
    char buf[32];

    snprintf(buf, sizeof(buf), "avg V: %.1f", (double)s->avg_voltage_v);
    lv_label_set_text(ui_LabelAvgVoltage, buf);

    snprintf(buf, sizeof(buf), "avg A: %.2f", (double)s->avg_current_a);
    lv_label_set_text(ui_LabelAvgCurrent, buf);

    snprintf(buf, sizeof(buf), "avg C: %.1f", (double)s->avg_temperature_c);
    lv_label_set_text(ui_LabelAvgTemperature, buf);

    snprintf(buf, sizeof(buf), "peak V: %.1f", (double)p->peak_voltage_v);
    lv_label_set_text(ui_LabelPeakVoltage, buf);

    snprintf(buf, sizeof(buf), "peak A: %.2f", (double)p->peak_current_a);
    lv_label_set_text(ui_LabelPeakCurrent, buf);

    snprintf(buf, sizeof(buf), "peak C: %.1f", (double)p->peak_temperature_c);
    lv_label_set_text(ui_LabelPeakTemperature, buf);

    snprintf(buf, sizeof(buf), "outliers: %u", (unsigned)s->outlier_count);
    lv_label_set_text(ui_LabelOutlierCount, buf);

    lv_label_set_text(ui_LabelOutlierBadge, s->last_sample_was_outlier ? "spike rejected" : "");
}

static void format_labels_from_climate(float room_temp_f, thermostat_state_t state, boost_state_t boost) {
    char buf[32];

    lv_label_set_text(ui_LabelThermostatState, state == THERMOSTAT_STATE_HEATING ? "HEATING" : "IDLE");
    lv_obj_set_style_text_color(ui_LabelThermostatState,
        state == THERMOSTAT_STATE_HEATING ? lv_color_hex(0xFF9F4F) : lv_color_hex(0x4FC3F7), 0);

    snprintf(buf, sizeof(buf), "room: %.1f F", (double)room_temp_f);
    lv_label_set_text(ui_LabelRoomTemp, buf);

    if (boost.active) {
        snprintf(buf, sizeof(buf), "boost: on (%us)", (unsigned)boost.seconds_remaining);
    } else {
        snprintf(buf, sizeof(buf), "boost: off");
    }
    lv_label_set_text(ui_LabelBoostStatus, buf);
}

static void refresh_timer_cb(lv_timer_t *timer) {
    LV_UNUSED(timer);

    sensor_reading_t reading = sensor_sim_read();
    stats_update(&reading);
    storage_update_peaks(reading.voltage_v, reading.current_a, reading.temperature_c);

    stats_snapshot_t snapshot = stats_get_snapshot();
    peak_values_t peaks = storage_get_peaks();

    format_labels_from_reading(&reading);
    format_labels_from_stats(&snapshot, &peaks);

    float room_temp_f = climate_sim_read_room_temp_f();
    thermostat_update(room_temp_f);
    boost_mode_tick(REFRESH_PERIOD_MS);

    format_labels_from_climate(room_temp_f, thermostat_get_state(), boost_mode_get_state());
}

void ui_events_init(void) {
    lv_timer_create(refresh_timer_cb, REFRESH_PERIOD_MS, NULL);
}

void ui_event_BtnResetPeaks(lv_event_t *e) {
    LV_UNUSED(e);
    storage_reset_peaks();
    lv_label_set_text(ui_LabelSettingsStatus, "peaks reset");
}

void ui_event_SliderBrightness(lv_event_t *e) {
    lv_obj_t *slider = lv_event_get_target(e);
    int32_t value = lv_slider_get_value(slider);

    char buf[24];
    snprintf(buf, sizeof(buf), "brightness: %d%%", (int)value);
    lv_label_set_text(ui_LabelBrightnessValue, buf);

    // Demo-only: no real backlight PWM pin is driven here. A real
    // build would call e.g. ledcWrite(BACKLIGHT_CHANNEL, value) from
    // this same handler.
}

void ui_event_BtnBoost(lv_event_t *e) {
    LV_UNUSED(e);
    boost_mode_toggle();
    // No direct label update here — the refresh timer picks up the
    // new state on its next tick (within REFRESH_PERIOD_MS), same as
    // every other value on this screen. Keeps one code path
    // responsible for what the labels say instead of two.
}
