#include "touch_input.h"

#include <CST816S.h>

#include "touch_setup.h"

namespace {

CST816S g_touch(TOUCH_SDA_PIN, TOUCH_SCL_PIN, TOUCH_RST_PIN, TOUCH_IRQ_PIN);

bool g_pressed = false;
int16_t g_last_x = 0;
int16_t g_last_y = 0;

} // namespace

void touch_input_init() {
    g_touch.begin();
}

touch_sample_t touch_input_poll() {
    // available() is edge-triggered: true once per Down/Up/Contact
    // event, false on every other poll. We latch "pressed" across
    // those silent polls so a caller sampling on a timer still sees a
    // held touch as held, not as a flicker of single-frame presses.
    if (g_touch.available()) {
        switch (g_touch.data.event) {
            case 1: // Up
                g_pressed = false;
                break;
            default: // 0 = Down, 2 = Contact
                g_pressed = true;
                g_last_x = (int16_t)g_touch.data.x;
                g_last_y = (int16_t)g_touch.data.y;
                break;
        }
    }

    touch_sample_t sample;
    sample.pressed = g_pressed;
    sample.x = g_last_x;
    sample.y = g_last_y;
    return sample;
}
