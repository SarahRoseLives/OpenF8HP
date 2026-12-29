#ifndef ZONE_EDIT_H
#define ZONE_EDIT_H
#include <stdint.h>
#include <stdbool.h>

/* ZONE_EDIT (session-only): toggle a channel's scan-skip flag.
 * No codeplug writes; resets on reboot. */
static inline bool zone_skip_toggle(uint8_t *skips, uint16_t n, uint16_t pos) {
    if (!skips || pos >= n) return false;
    skips[pos] = skips[pos] ? 0 : 1;
    return skips[pos] != 0;
}
#endif
