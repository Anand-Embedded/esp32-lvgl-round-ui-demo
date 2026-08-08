#include "thermostat.h"

#include <assert.h>

namespace {

thermostat_config_t g_config = {68.0f, 72.0f};
thermostat_state_t g_state = THERMOSTAT_STATE_IDLE;

} // namespace

void thermostat_init(thermostat_config_t config) {
    assert(config.on_below_f < config.off_above_f);
    g_config = config;
    g_state = THERMOSTAT_STATE_IDLE;
}

void thermostat_update(float temp_f) {
    switch (g_state) {
        case THERMOSTAT_STATE_IDLE:
            if (temp_f < g_config.on_below_f) {
                g_state = THERMOSTAT_STATE_HEATING;
            }
            // else: stays IDLE, including the whole deadband range —
            // this is the "no chatter" behavior, not a bug.
            break;

        case THERMOSTAT_STATE_HEATING:
            if (temp_f > g_config.off_above_f) {
                g_state = THERMOSTAT_STATE_IDLE;
            }
            // else: stays HEATING through the deadband too.
            break;
    }
}

thermostat_state_t thermostat_get_state() {
    return g_state;
}
