#pragma once
// Rolling average + outlier rejection over the simulated sensor stream.
// Pure application logic — no LVGL, no display code, testable on its
// own if this were pulled into a host-side unit test later.

#include <stdint.h>
#include <stdbool.h>

#include "sensor_sim.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    float avg_voltage_v;
    float avg_current_a;
    float avg_temperature_c;
    uint32_t sample_count;
    uint32_t outlier_count;
    bool last_sample_was_outlier;
} stats_snapshot_t;

// Call once from setup().
void stats_init(void);

// Feed one new reading into the rolling window. Runs outlier detection
// against the current mean/stddev of the window *before* the new
// sample is folded in, so a spike doesn't skew the threshold used to
// judge itself.
void stats_update(const sensor_reading_t *reading);

stats_snapshot_t stats_get_snapshot(void);

#ifdef __cplusplus
} /* extern "C" */
#endif
