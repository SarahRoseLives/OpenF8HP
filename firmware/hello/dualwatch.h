#ifndef DUALWATCH_H
#define DUALWATCH_H
#include <stdint.h>
#include <stdbool.h>

/* DUAL_WATCH: alternate RX between VFO A and B. PTT uses the
 * currently-displayed VFO. */
typedef struct {
    bool enabled;
    uint16_t ticks;   /* 10 ms ticks on current VFO */
} DualWatchState;

#define DW_HOLD_TICKS 50u   /* 500 ms per VFO */

static inline bool dw_should_switch(const DualWatchState *s) {
    return s->enabled && s->ticks >= DW_HOLD_TICKS;
}
#endif
