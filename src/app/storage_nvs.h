#pragma once
// Peak-value persistence backed by ESP32 NVS (flash), via the Arduino
// `Preferences` wrapper. Kept as its own module, separate from both
// the sensor simulator and the stats engine, because on real hardware
// this is the piece that would get swapped for a different backend
// (e.g. a config partition) without touching averaging/outlier logic.
//
// This is a working implementation, not a mock — it does real
// Preferences/NVS calls. It is called out as a "stub" in the repo
// description only in the sense that it has never been exercised on
// physical flash; see the README for what's verified vs not.

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    float peak_voltage_v;
    float peak_current_a;
    float peak_temperature_c;
} peak_values_t;

// Opens the NVS namespace. Call once from setup().
void storage_init(void);

// Compares against the stored peaks and persists any new peak. Cheap
// no-op writes are avoided by only calling Preferences::putFloat when
// a value actually increased.
void storage_update_peaks(float voltage_v, float current_a, float temperature_c);

peak_values_t storage_get_peaks(void);

// Clears persisted peaks back to zero (wired to the Settings screen).
void storage_reset_peaks(void);

#ifdef __cplusplus
} /* extern "C" */
#endif
