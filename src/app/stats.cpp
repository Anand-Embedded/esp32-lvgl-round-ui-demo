#include "stats.h"

#include <math.h>

namespace {

constexpr size_t kWindowSize = 20;
constexpr float kOutlierZScore = 2.5f;

float g_voltage_window[kWindowSize] = {0};
float g_current_window[kWindowSize] = {0};
float g_temperature_window[kWindowSize] = {0};

size_t g_write_index = 0;
size_t g_filled = 0; // grows to kWindowSize, then stays there

uint32_t g_sample_count = 0;
uint32_t g_outlier_count = 0;
bool g_last_sample_was_outlier = false;

float mean_of(const float *window) {
    if (g_filled == 0) return 0.0f;
    float sum = 0.0f;
    for (size_t i = 0; i < g_filled; i++) sum += window[i];
    return sum / g_filled;
}

float stddev_of(const float *window, float mean) {
    if (g_filled < 2) return 0.0f;
    float sum_sq = 0.0f;
    for (size_t i = 0; i < g_filled; i++) {
        float d = window[i] - mean;
        sum_sq += d * d;
    }
    return sqrtf(sum_sq / g_filled);
}

bool is_outlier(float value, const float *window) {
    if (g_filled < 5) return false; // not enough history to judge yet
    float mean = mean_of(window);
    float sd = stddev_of(window, mean);
    if (sd < 1e-4f) return false; // window is flat; nothing to compare against
    return fabsf(value - mean) / sd > kOutlierZScore;
}

} // namespace

void stats_init() {
    g_write_index = 0;
    g_filled = 0;
    g_sample_count = 0;
    g_outlier_count = 0;
    g_last_sample_was_outlier = false;
}

void stats_update(const sensor_reading_t *reading) {
    g_sample_count++;

    // Judge the voltage channel against the window as-is (the sample
    // hasn't been folded in yet), since that's the channel the
    // simulator spikes for demo purposes.
    g_last_sample_was_outlier = is_outlier(reading->voltage_v, g_voltage_window);
    if (g_last_sample_was_outlier) {
        g_outlier_count++;
        // Outliers still get recorded (a real spike is real data), but
        // they don't get to define "the outlier" for the *next* sample
        // by skewing the window, so we skip folding them in.
        return;
    }

    g_voltage_window[g_write_index] = reading->voltage_v;
    g_current_window[g_write_index] = reading->current_a;
    g_temperature_window[g_write_index] = reading->temperature_c;

    g_write_index = (g_write_index + 1) % kWindowSize;
    if (g_filled < kWindowSize) g_filled++;
}

stats_snapshot_t stats_get_snapshot() {
    stats_snapshot_t s;
    s.avg_voltage_v = mean_of(g_voltage_window);
    s.avg_current_a = mean_of(g_current_window);
    s.avg_temperature_c = mean_of(g_temperature_window);
    s.sample_count = g_sample_count;
    s.outlier_count = g_outlier_count;
    s.last_sample_was_outlier = g_last_sample_was_outlier;
    return s;
}
