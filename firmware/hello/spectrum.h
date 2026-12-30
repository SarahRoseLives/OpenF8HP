#ifndef SPECTRUM_H
#define SPECTRUM_H
#include <stdint.h>
#include <stdbool.h>

/* Pure spectrum/waterfall logic: span, centre, shade and peak-hold.
 * No RF, no display. The firmware sweeps SPEC_COLS frequencies with
 * rf_rx_fast(), shades each RSSI with spec_shade(), shifts the history
 * down one row, and redraws. */

#define SPEC_COLS 80          /* 2 px per column = 160 px wide */
#define SPEC_ROWS 52          /* waterfall rows (newest at top) */
#define SPEC_MAX_HZ 999999000u
#define SPEC_MIN_HZ 30000000u /* 30 MHz: RX_EXT floor; 100 MHz when RX_EXT off */
#define SPEC_LOCK_SHADE 9      /* shade >= this locks (dwell) on the signal */

typedef enum { SPEC_SPAN_2M = 0, SPEC_SPAN_20M, SPEC_SPAN_200M, SPEC_SPAN_COUNT } SpecSpan;

typedef struct {
    uint32_t center_hz;
    SpecSpan span;
} SpecState;

static inline uint32_t spec_span_hz(SpecSpan s) {
    switch (s) {
    case SPEC_SPAN_2M:  return 2000000u;
    case SPEC_SPAN_20M: return 20000000u;
    case SPEC_SPAN_200M: return 200000000u;
    default:            return 2000000u;
    }
}

/* Bin width: span / SPEC_COLS (25 kHz / 250 kHz / 2.5 MHz). */
static inline uint32_t spec_bin_hz(SpecSpan s) {
    return spec_span_hz(s) / SPEC_COLS;
}

/* Frequency at the centre of column `col` (0 = low edge). */
static inline uint32_t spec_freq_for_col(const SpecState *st, uint8_t col) {
    uint32_t bin = spec_bin_hz(st->span);
    uint32_t lo = st->center_hz - spec_span_hz(st->span) / 2u;
    return lo + (uint32_t)col * bin + bin / 2u;
}

/* Keep the whole span inside [min_hz, SPEC_MAX_HZ]. */
static inline uint32_t spec_clamp_center(uint32_t center, SpecSpan span, uint32_t min_hz) {
    uint32_t half = spec_span_hz(span) / 2u;
    if (center < min_hz + half) center = min_hz + half;
    if (center > SPEC_MAX_HZ - half) center = SPEC_MAX_HZ - half;
    return center;
}

static inline void spec_init(SpecState *st, uint32_t center_hz, uint32_t min_hz) {
    st->span = SPEC_SPAN_20M;
    st->center_hz = spec_clamp_center(center_hz, st->span, min_hz);
}

/* RSSI (0..255) -> shade 0..15 (turbo-ish ramp in spec_color()). */
static inline uint8_t spec_shade(uint16_t rssi) {
    uint8_t s = (uint8_t)(rssi >> 4);
    return s > 15 ? 15 : s;
}

static const uint16_t spec_palette[16] = {
    0x0000, 0x001F, 0x07FF, 0x07E0, 0x7FFF, 0xFFFF, 0xFFE0, 0xFF80,
    0xFF00, 0xF800, 0xF81F, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
};

static inline uint16_t spec_color(uint8_t shade) {
    return spec_palette[shade & 0xF];
}

/* Peak hold: peak[col] = max(peak[col], level); decays 1 per sweep. */
static inline void spec_peak_update(uint8_t peak[SPEC_COLS], const uint8_t levels[SPEC_COLS]) {
    for (uint8_t i = 0; i < SPEC_COLS; i++)
        if (levels[i] > peak[i]) peak[i] = levels[i];
}
static inline void spec_peak_decay(uint8_t peak[SPEC_COLS]) {
    for (uint8_t i = 0; i < SPEC_COLS; i++)
        if (peak[i]) peak[i]--;
}

/* Column of the strongest level, or 0xFF when all zero. */
static inline uint8_t spec_strongest_col(const uint8_t levels[SPEC_COLS]) {
    uint8_t best = 0xFF, bestv = 0;
    for (uint8_t i = 0; i < SPEC_COLS; i++)
        if (levels[i] > bestv) { bestv = levels[i]; best = i; }
    return best;
}

#endif
