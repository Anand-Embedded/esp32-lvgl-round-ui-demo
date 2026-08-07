#include "sensor_sim.h"

#include <Arduino.h>
#include <math.h>

namespace {

constexpr float kNominalVoltage = 12.0f;
constexpr float kNominalCurrent = 1.5f;
constexpr float kNominalTemperature = 32.0f;

// Sample counter drives the sine phase instead of millis() directly so
// the waveform period doesn't depend on how often the caller polls.
uint32_t g_sample_count = 0;

float pseudo_noise(float amplitude) {
    // Cheap deterministic "noise": no need for true randomness in a demo,
    // and avoids pulling in a heavier PRNG dependency.
    long r = random(-1000, 1000);
    return (r / 1000.0f) * amplitude;
}

} // namespace

void sensor_sim_init() {
    randomSeed(analogRead(0) + micros());
    g_sample_count = 0;
}

sensor_reading_t sensor_sim_read() {
    float t = g_sample_count * 0.15f;
    g_sample_count++;

    sensor_reading_t r;
    r.voltage_v = kNominalVoltage + sinf(t) * 0.6f + pseudo_noise(0.08f);
    r.current_a = kNominalCurrent + sinf(t * 1.7f + 1.0f) * 0.35f + pseudo_noise(0.05f);
    r.temperature_c = kNominalTemperature + sinf(t * 0.3f) * 3.0f + pseudo_noise(0.15f);

    // Every ~80 samples, inject a one-off spike so the outlier detector
    // in app/stats.cpp has a real event to catch and log.
    if (g_sample_count % 83 == 0) {
        r.voltage_v += 4.5f;
    }

    r.timestamp_ms = millis();
    return r;
}
