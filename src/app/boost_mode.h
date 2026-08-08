#pragma once
// "Boost Mode" — a touch-triggered, self-expiring override state.
// Deliberately trivial logic (a toggle + a countdown), but it's the
// same shape as a real boost-heat/turbo-fan override: a UI action
// flips a flag, and the flag clears itself on a timer without needing
// a second tap. Zero LVGL, zero touch-driver code — it only knows
// "activate" and "how much time is left."

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    bool active;
    uint32_t seconds_remaining;
} boost_state_t;

// Call once from setup().
void boost_mode_init(void);

// Wired to the Boost button's tap handler in ui_events.c. Turns boost
// on with a fresh countdown; tapping again while active cancels it
// early instead of restarting the timer, so the button always means
// "toggle," not "add more time."
void boost_mode_toggle(void);

// Call once per refresh cycle with the elapsed time since the last
// call, in milliseconds. Counts the countdown down and auto-clears
// `active` at zero.
void boost_mode_tick(uint32_t elapsed_ms);

boost_state_t boost_mode_get_state(void);

#ifdef __cplusplus
} /* extern "C" */
#endif
