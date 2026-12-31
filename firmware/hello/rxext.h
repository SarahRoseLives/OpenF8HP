#ifndef RXEXT_H
#define RXEXT_H
#include <stdint.h>
#include <stdbool.h>

/* RX_EXT: allow VFO tuning below the rated 100 MHz floor (down to
 * 30 MHz) when enabled. Above 999.999 MHz is never allowed. */
#define RXEXT_MIN_HZ 30000000u
#define RXEXT_MAX_HZ 999999000u
#define RX_MIN_HZ 100000000u

static inline bool rxext_in_range(uint32_t hz, bool ext) {
    if (hz > RXEXT_MAX_HZ) return false;
    return ext ? hz >= RXEXT_MIN_HZ : hz >= RX_MIN_HZ;
}
#endif
