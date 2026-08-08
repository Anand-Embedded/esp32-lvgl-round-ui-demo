#include "climate_sim.h"

#include <Arduino.h>
#include <math.h>

namespace {

constexpr float kCenterF = 70.0f;
constexpr float kAmplitudeF = 6.0f; // sweeps ~64F to ~76F, crossing both setpoints

uint32_t g_sample_count = 0;

} // namespace

void climate_sim_init() {
    g_sample_count = 0;
}

float climate_sim_read_room_temp_f() {
    // Slow enough that the HEATING/IDLE transition is visible on
    // screen over ~1-2 minutes rather than flickering every sample.
    float t = g_sample_count * 0.02f;
    g_sample_count++;

    float noise = (random(-100, 100) / 100.0f) * 0.3f;
    return kCenterF + sinf(t) * kAmplitudeF + noise;
}
