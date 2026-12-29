#ifndef CHANLIST_H
#define CHANLIST_H
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/* Pure channel-list navigation. No flash, no RF, no display: the
 * firmware previews on move and commits on select. */

typedef struct {
    uint32_t hz;          /* receive frequency, Hz */
    uint16_t idx;         /* codeplug channel index */
    char name[13];        /* NUL-terminated channel name */
} ChanEntry;

typedef struct {
    const ChanEntry *ch;  /* channel list, in codeplug order */
    uint16_t n;
    uint16_t pos;         /* current index */
    uint16_t start;       /* index to restore on cancel */
} ChanListState;

/* Open on the entry matching hz (first match), else on the first
 * entry. Returns false for an empty list. */
static inline bool chanlist_open(ChanListState *s, const ChanEntry *ch,
                                 uint16_t n, uint32_t hz) {
    if (!ch || n == 0) return false;
    s->ch = ch; s->n = n; s->pos = 0; s->start = 0;
    for (uint16_t i = 0; i < n; i++) {
        if (ch[i].hz == hz) { s->pos = i; s->start = i; break; }
    }
    return true;
}

/* Move by delta (negative = previous), wrapping. False if empty. */
static inline bool chanlist_move(ChanListState *s, int delta) {
    if (!s->ch || s->n == 0) return false;
    int pos = (int)s->pos + delta;
    pos %= (int)s->n;
    if (pos < 0) pos += (int)s->n;
    s->pos = (uint16_t)pos;
    return true;
}

/* Jump to the entry with codeplug index `idx`. Returns false (pos
 * unchanged) when no entry has that index. */
static inline bool chanlist_jump(ChanListState *s, uint16_t idx) {
    if (!s->ch || s->n == 0) return false;
    for (uint16_t i = 0; i < s->n; i++) {
        if (s->ch[i].idx == idx) { s->pos = i; return true; }
    }
    return false;
}

/* Current entry, or NULL when empty. */
static inline const ChanEntry *chanlist_current(const ChanListState *s) {
    if (!s->ch || s->n == 0) return NULL;
    return &s->ch[s->pos];
}
#endif
