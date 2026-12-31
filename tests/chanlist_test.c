#include "../firmware/hello/chan_data.h"
#include <stdio.h>
#include <string.h>

int main(void) {
    int fails = 0;
    ChanListState s;
    if (CHAN_COUNT < 100) { printf("FAIL: CHAN_COUNT=%u want >=100\n", CHAN_COUNT); fails++; }
    if (chan_entries[0].hz != 462562500u || strcmp(chan_entries[0].name, "FRS 01")) {
        printf("FAIL: first entry %u %s\n", chan_entries[0].hz, chan_entries[0].name); fails++;
    }
    for (unsigned i = 0; i < CHAN_COUNT; i++) {
        if (chan_entries[i].hz < 100000000u || chan_entries[i].hz > 999999000u) {
            printf("FAIL: bad hz at %u\n", i); fails++;
        }
        if (chan_entries[i].name[0] == 0) { printf("FAIL: empty name %u\n", i); fails++; }
        if (i && chan_entries[i].idx <= chan_entries[i - 1].idx) {
            printf("FAIL: idx not ascending at %u\n", i); fails++;
        }
    }
    if (!chanlist_open(&s, chan_entries, CHAN_COUNT, 462562500u) || s.pos != 0) {
        printf("FAIL: open on FRS 01\n"); fails++;
    }
    if (!chanlist_open(&s, chan_entries, CHAN_COUNT, 999999000u) || s.pos != 0) {
        printf("FAIL: unmatched open should land on first\n"); fails++;
    }
    if (!chanlist_move(&s, -1) || s.pos != CHAN_COUNT - 1) { printf("FAIL: wrap prev\n"); fails++; }
    if (!chanlist_move(&s, 1) || s.pos != 0) { printf("FAIL: wrap next\n"); fails++; }
    if (chanlist_open(&s, chan_entries, 0, 0u)) { printf("FAIL: empty open must fail\n"); fails++; }
    if (!chanlist_open(&s, chan_entries, CHAN_COUNT, 0u) ||
        !chanlist_jump(&s, 211) || s.pos != CHAN_COUNT - 1 ||
        chan_entries[s.pos].idx != 211) {
        printf("FAIL: jump to 211\n"); fails++;
    }
    if (chanlist_jump(&s, 999) || s.pos != CHAN_COUNT - 1) {
        printf("FAIL: jump to 999 must fail and keep pos\n"); fails++;
    }
    printf(fails ? "FAILURES %d\n" : "all chanlist tests passed\n", fails);
    return fails != 0;
}
