#pragma once
// Simulated room-ambient temperature source for the thermostat demo.
// Deliberately separate from sensor_sim.h (which simulates the
// Monitor screen's device voltage/current/temperature) — this is a
// different physical quantity in a different control loop, and
// keeping them apart means thermostat.cpp's hysteresis logic never
// has to know or care where its temperature reading comes from.

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Call once from setup().
void climate_sim_init(void);

// Slow random walk around a settling point, in Fahrenheit — meant to
// drift back and forth across the thermostat's deadband over the
// course of a couple of minutes so the HEATING/IDLE transition is
// actually observable, not just a hardcoded fixed value.
float climate_sim_read_room_temp_f(void);

#ifdef __cplusplus
} /* extern "C" */
#endif
