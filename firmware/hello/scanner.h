#ifndef SCANNER_H
#define SCANNER_H
#include <stdint.h>
#include <stdbool.h>

/* Pure scanner state machine. No flash, no RF, no display: the firmware
 * loop tunes on SCAN_TUNE, holds on SCAN_HOLD, and calls scan_tick()
 * once per 10 ms. Temporary skips live only in skip_bits (session only). */

typedef struct {
    uint32_t hz;          /* receive frequency, Hz */
    char name[13];        /* NUL-terminated channel name */
    uint8_t excluded;     /* stored scan exclusion from the codeplug */
} ScanChannel;

typedef enum { SCAN_STAY = 0, SCAN_TUNE, SCAN_HOLD, SCAN_END } ScanAction;

#define SCAN_MAX_CH 128
#define SCAN_SETTLE_TICKS 1u /* 10 ms: fast scan; PLL settle handled by rf_rx_fast */

typedef struct {
    const ScanChannel *ch; /* zone channel list, in scan order */
    uint16_t n;
    uint16_t pos;          /* current index */
    uint16_t start;        /* index to restore on stop */
    uint8_t active;
    uint8_t held;
    uint8_t settle;        /* ticks left before squelch is trusted */
    uint32_t skip[SCAN_MAX_CH / 32]; /* session-only temporary skips */
} ScanState;

static inline bool scan_is_skipped(const ScanState *s, uint16_t i) {
    return (s->skip[i >> 5] >> (i & 31u)) & 1u;
}
static inline void scan_mark_skipped(ScanState *s, uint16_t i) {
    s->skip[i >> 5] |= 1u << (i & 31u);
}

/* Advance to the next usable channel, wrapping. Returns false when every
 * channel is excluded or temporarily skipped. */
static inline bool scan_advance(ScanState *s) {
    for (uint16_t tried = 0; tried < s->n; tried++) {
        s->pos = (uint16_t)((s->pos + 1u) % s->n);
        if (!s->ch[s->pos].excluded && !scan_is_skipped(s, s->pos)) {
            return true;
        }
    }
    return false;
}

/* Start scanning from `start` (the current channel). Returns false for an
 * empty zone or one with no usable channel. */
static inline bool scan_start(ScanState *s, const ScanChannel *ch, uint16_t n,
                              uint16_t start) {
    if (!ch || n == 0) return false;
    s->ch = ch; s->n = n; s->start = start; s->pos = start;
    s->active = 1; s->held = 0; s->settle = SCAN_SETTLE_TICKS;
    for (uint32_t i = 0; i < sizeof(s->skip) / sizeof(s->skip[0]); i++) s->skip[i] = 0;
    if (s->ch[s->pos].excluded) return scan_advance(s) && (s->active = 1, true);
    return true;
}

/* One 10 ms tick. Returns SCAN_HOLD when signal is above threshold, else
 * SCAN_TUNE when the caller must retune to pos. */
static inline ScanAction scan_tick(ScanState *s, uint16_t rssi, uint16_t threshold) {
    if (!s->active || s->n == 0) return SCAN_END;
    if (s->held) return SCAN_HOLD;
    if (s->settle) { s->settle--; return SCAN_STAY; }
    if (rssi >= threshold) { s->held = 1; return SCAN_HOLD; }
    return SCAN_TUNE; /* caller retunes, then calls scan_advance via scan_next */
}

/* Move to the next channel after a failed tick; false = all done. */
static inline bool scan_next(ScanState *s) {
    if (!scan_advance(s)) { s->active = 0; return false; }
    s->held = 0; s->settle = SCAN_SETTLE_TICKS;
    return true;
}

/* Temporarily skip the current channel for this session only. */
static inline bool scan_skip(ScanState *s) {
    scan_mark_skipped(s, s->pos);
    return scan_next(s);
}

/* Stop and restore the starting channel index. */
static inline uint16_t scan_stop(ScanState *s) {
    uint16_t r = s->start;
    s->active = 0; s->held = 0;
    return r;
}
#endif
