#include "storage_nvs.h"

#include <Preferences.h>

namespace {

Preferences g_prefs;
const char *kNamespace = "peakvals";

const char *kKeyPeakV = "peak_v";
const char *kKeyPeakA = "peak_a";
const char *kKeyPeakC = "peak_c";

} // namespace

void storage_init() {
    g_prefs.begin(kNamespace, /*readOnly=*/false);
}

void storage_update_peaks(float voltage_v, float current_a, float temperature_c) {
    peak_values_t current = storage_get_peaks();

    if (voltage_v > current.peak_voltage_v) {
        g_prefs.putFloat(kKeyPeakV, voltage_v);
    }
    if (current_a > current.peak_current_a) {
        g_prefs.putFloat(kKeyPeakA, current_a);
    }
    if (temperature_c > current.peak_temperature_c) {
        g_prefs.putFloat(kKeyPeakC, temperature_c);
    }
}

peak_values_t storage_get_peaks() {
    peak_values_t p;
    p.peak_voltage_v = g_prefs.getFloat(kKeyPeakV, 0.0f);
    p.peak_current_a = g_prefs.getFloat(kKeyPeakA, 0.0f);
    p.peak_temperature_c = g_prefs.getFloat(kKeyPeakC, 0.0f);
    return p;
}

void storage_reset_peaks() {
    g_prefs.putFloat(kKeyPeakV, 0.0f);
    g_prefs.putFloat(kKeyPeakA, 0.0f);
    g_prefs.putFloat(kKeyPeakC, 0.0f);
}
