#ifndef VOX_H
#define VOX_H
#include <stdint.h>
#include <stdbool.h>

/* VOX: key TX from the PA0/AFOUT mic tap. Thresholds are raw ADC
 * counts on PA0; bench-verify the tap carries mic audio in TX. */
#define VOX_ON_LEVEL 200u
#define VOX_OFF_LEVEL 100u

typedef struct {
    bool active;
    uint16_t hang_ticks; /* 10 ms ticks of silence before key-down ends */
} VoxState;

static inline bool vox_should_key(const VoxState *s, uint16_t level) {
    return level >= VOX_ON_LEVEL || s->active;
}

static inline bool vox_should_drop(const VoxState *s, uint16_t level) {
    return s->active && level < VOX_OFF_LEVEL && s->hang_ticks == 0;
}
#endif
