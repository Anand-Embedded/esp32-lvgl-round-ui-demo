#pragma once
// Simulated sensor source. Stands in for a real ADC/voltage-divider/
// current-shunt/thermistor read so the UI/app-logic split can be
// demonstrated and compiled without any physical hardware attached.
//
// Nothing in this file knows LVGL exists — it is pure application data.
//
// Declared extern "C" so ui_events.c (plain C, matching the SquareLine
// convention) can call straight into this C++-implemented module
// without name-mangling issues.

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    float voltage_v;
    float current_a;
    float temperature_c;
    uint32_t timestamp_ms;
} sensor_reading_t;

// Call once from setup().
void sensor_sim_init(void);

// Produces the next simulated reading. Values wander along slow sine
// waves (to look like a plausible live signal) with random noise on
// top, and occasionally injects a one-sample spike so the outlier
// detector in app/stats has something real to reject.
sensor_reading_t sensor_sim_read(void);

#ifdef __cplusplus
} /* extern "C" */
#endif
