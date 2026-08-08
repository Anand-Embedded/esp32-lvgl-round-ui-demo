// main.cpp — composition root only.
//
// Owns hardware bring-up (TFT_eSPI + LVGL init, tick source, the BOOT
// button) and calls into ui_init()/app_*_init() once each at boot.
// Nothing UI- or sensor-specific is decided here; it just wires the
// pieces from ui/ and src/app/ together.

#include <Arduino.h>
#include <TFT_eSPI.h>
#include <lvgl.h>

#include "ui.h"
#include "sensor_sim.h"
#include "stats.h"
#include "storage_nvs.h"
#include "touch_input.h"
#include "climate_sim.h"
#include "thermostat.h"
#include "boost_mode.h"

namespace {

constexpr uint8_t kBootButtonPin = 0; // ESP32-S3 BOOT/GPIO0, active-low
constexpr uint32_t kDebounceMs = 40;

TFT_eSPI tft = TFT_eSPI();

constexpr uint16_t kDrawBufRows = 40; // partial buffer: predictable RAM use
lv_disp_draw_buf_t g_draw_buf;
lv_color_t g_buf1[TFT_WIDTH * kDrawBufRows];

lv_disp_drv_t g_disp_drv;
lv_indev_drv_t g_indev_drv;

uint32_t g_last_tick_ms = 0;
uint32_t g_last_button_change_ms = 0;
int g_last_button_state = HIGH;

void disp_flush_cb(lv_disp_drv_t *drv, const lv_area_t *area, lv_color_t *color_p) {
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1, w, h);
    tft.pushColors((uint16_t *)&color_p->full, w * h, true);
    tft.endWrite();

    lv_disp_flush_ready(drv);
}

// LVGL's indev contract: report the last known point even on
// RELEASED, not just while PRESSED — LVGL uses that cached point for
// its own release/click bookkeping (e.g. deciding whether a release
// lands on the same widget the press started on).
void touch_read_cb(lv_indev_drv_t *drv, lv_indev_data_t *data) {
    LV_UNUSED(drv);

    touch_sample_t sample = touch_input_poll();
    data->point.x = sample.x;
    data->point.y = sample.y;
    data->state = sample.pressed ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}

void poll_boot_button() {
    int reading = digitalRead(kBootButtonPin);
    uint32_t now = millis();

    if (reading != g_last_button_state) {
        g_last_button_change_ms = now;
    }

    if ((now - g_last_button_change_ms) > kDebounceMs && reading != g_last_button_state) {
        g_last_button_state = reading;
        if (reading == LOW) { // pressed (active-low)
            ui_next_screen();
        }
    }

    g_last_button_state = reading;
}

} // namespace

void setup() {
    Serial.begin(115200);

    pinMode(kBootButtonPin, INPUT_PULLUP);

    tft.init();
    tft.setRotation(0);
    tft.fillScreen(TFT_BLACK);

    lv_init();

    lv_disp_draw_buf_init(&g_draw_buf, g_buf1, NULL, TFT_WIDTH * kDrawBufRows);

    lv_disp_drv_init(&g_disp_drv);
    g_disp_drv.hor_res = TFT_WIDTH;
    g_disp_drv.ver_res = TFT_HEIGHT;
    g_disp_drv.flush_cb = disp_flush_cb;
    g_disp_drv.draw_buf = &g_draw_buf;
    lv_disp_drv_register(&g_disp_drv);

    touch_input_init();
    lv_indev_drv_init(&g_indev_drv);
    g_indev_drv.type = LV_INDEV_TYPE_POINTER;
    g_indev_drv.read_cb = touch_read_cb;
    lv_indev_drv_register(&g_indev_drv);

    sensor_sim_init();
    stats_init();
    storage_init();

    climate_sim_init();
    thermostat_config_t thermo_config = {68.0f, 72.0f};
    thermostat_init(thermo_config);
    boost_mode_init();

    ui_init();

    g_last_tick_ms = millis();
}

void loop() {
    uint32_t now = millis();
    lv_tick_inc(now - g_last_tick_ms);
    g_last_tick_ms = now;

    lv_timer_handler();
    poll_boot_button();

    delay(5);
}
