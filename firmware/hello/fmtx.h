#ifndef FMTX_H
#define FMTX_H
#include <stdint.h>

/* FM_TX_TONES: 1750 Hz burst on key-down (tone chip 0x71 word) and
 * roger beep on key-up. Word = hz * 103245 / 10000 (same as DTMF/BEEP). */
#define FM_TX_BURST_HZ 1750u
#define FM_TX_BURST_MS 200u

static inline uint16_t fmtx_burst_word(void) {
    return (uint16_t)((uint32_t)FM_TX_BURST_HZ * 103245u / 10000u);
}
#endif
