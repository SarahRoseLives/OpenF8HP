#ifndef BATTERY_H
#define BATTERY_H
#include <stdint.h>

/* PA1 divider, measured on hardware (docs/log.md): raw 48..70 spans
 * empty..full (62 -> ~62%). The old 605..845 range never matched the
 * real divider, so every real reading mapped to 0%. */
#define BAT_RAW_EMPTY 48u
#define BAT_RAW_FULL 70u

static inline uint8_t battery_pct_from_raw(uint16_t raw) {
    if (raw <= BAT_RAW_EMPTY) return 0;
    if (raw >= BAT_RAW_FULL) return 100;
    return (uint8_t)(((uint32_t)raw - BAT_RAW_EMPTY) * 100u /
                     (BAT_RAW_FULL - BAT_RAW_EMPTY));
}

static inline uint16_t battery_median3(uint16_t a, uint16_t b, uint16_t c) {
    if (a > b) { uint16_t t = a; a = b; b = t; }
    if (b > c) { uint16_t t = b; b = c; c = t; }
    if (a > b) { uint16_t t = a; a = b; b = t; }
    return b;
}
#endif
