#pragma once
// Hysteresis (deadband) thermostat control loop.
//
// Pure state machine, no Arduino/hardware dependency at all — this
// file and thermostat.cpp compile against nothing but <stdint.h> and
// <stdbool.h>, so they'd drop straight into a host-side unit test
// (e.g. compiled with plain gcc/g++ and a test runner) with no
// changes. That's deliberate: control logic like this is exactly the
// kind of thing worth testing against known temperature sequences
// before it ever touches a heater relay.
//
// Hysteresis, not a single threshold: without a deadband, a
// temperature sitting right at one cutoff would flip the output on
// every noisy sample ("chatter"), which is hard on real relay/contactor
// hardware. Two setpoints — turn ON below the lower one, turn OFF
// above the upper one, do nothing in between — means the state only
// changes when the temperature has moved meaningfully, not on every
// sample.

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    THERMOSTAT_STATE_IDLE = 0,
    THERMOSTAT_STATE_HEATING = 1,
} thermostat_state_t;

typedef struct {
    float on_below_f;   // heating turns ON when temp drops below this
    float off_above_f;  // heating turns OFF when temp rises above this
} thermostat_config_t;

// on_below_f must be < off_above_f (asserts in debug builds via the
// .cpp) — a deadband with the setpoints reversed or equal degenerates
// back into chattering single-threshold behavior, which defeats the
// point of this module.
void thermostat_init(thermostat_config_t config);

// Feed one new temperature reading in and let the state machine react.
// Pure function of (current_state, temp_f) -> next_state; call it as
// often as you have new readings, no internal timing assumptions.
void thermostat_update(float temp_f);

thermostat_state_t thermostat_get_state(void);

#ifdef __cplusplus
} /* extern "C" */
#endif
