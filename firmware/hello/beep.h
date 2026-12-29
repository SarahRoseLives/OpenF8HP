#ifndef BEEP_H
#define BEEP_H
#include <stdint.h>

/* Keypress beep: tone chip reg 0x70 (enable/gain) + 0x71 (tone word),
 * left in the current RX state. Bench-verify by ear. */
#define BEEP_HZ 1000u
#define BEEP_MS 50u

static inline uint16_t beep_tone_word(void) {
    return (uint16_t)((uint32_t)BEEP_HZ * 103245u / 10000u); /* 1000 -> 10324 */
}
#endif
