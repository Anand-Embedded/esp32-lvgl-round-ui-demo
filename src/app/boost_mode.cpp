#include "boost_mode.h"

namespace {

constexpr uint32_t kBoostDurationS = 60;

bool g_active = false;
uint32_t g_remaining_ms = 0;

} // namespace

void boost_mode_init() {
    g_active = false;
    g_remaining_ms = 0;
}

void boost_mode_toggle() {
    if (g_active) {
        g_active = false;
        g_remaining_ms = 0;
    } else {
        g_active = true;
        g_remaining_ms = kBoostDurationS * 1000U;
    }
}

void boost_mode_tick(uint32_t elapsed_ms) {
    if (!g_active) return;

    if (elapsed_ms >= g_remaining_ms) {
        g_remaining_ms = 0;
        g_active = false;
    } else {
        g_remaining_ms -= elapsed_ms;
    }
}

boost_state_t boost_mode_get_state() {
    boost_state_t s;
    s.active = g_active;
    s.seconds_remaining = (g_remaining_ms + 999U) / 1000U; // round up for display
    return s;
}
