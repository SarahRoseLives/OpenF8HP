#include "../firmware/hello/scanner.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static ScanChannel ch[4] = {{100, "A", 0}, {200, "B", 0}, {300, "C", 1}, {400, "D", 0}};
static ScanState s;
static int fails;
#define CHECK(x) do { if (!(x)) { printf("FAIL %d: %s\n", __LINE__, #x); fails++; } } while (0)

int main(void) {
    memset(&s, 0, sizeof(s));
    CHECK(scan_start(&s, ch, 0, 0) == false);                 /* empty zone */
    CHECK(scan_start(&s, ch, 4, 0) == true);
    CHECK(s.pos == 0);
    /* settle: 3 ticks of STAY before squelch trusted */
    CHECK(scan_tick(&s, 99, 50) == SCAN_STAY);
    CHECK(scan_tick(&s, 99, 50) == SCAN_STAY);
    CHECK(scan_tick(&s, 99, 50) == SCAN_STAY);
    CHECK(scan_tick(&s, 10, 50) == SCAN_TUNE);
    CHECK(scan_next(&s) && s.pos == 1);                      /* B */
    for (int i = 0; i < 3; i++) (void)scan_tick(&s, 0, 50);
    CHECK(scan_tick(&s, 60, 50) == SCAN_HOLD);               /* hold on signal */
    CHECK(scan_tick(&s, 0, 50) == SCAN_HOLD);                /* stay held */
    CHECK(scan_skip(&s) && s.pos == 3);                      /* skip B -> D, C excluded */
    CHECK(scan_is_skipped(&s, 1));
    for (int i = 0; i < 3; i++) (void)scan_tick(&s, 0, 50);
    CHECK(scan_tick(&s, 0, 50) == SCAN_TUNE);
    CHECK(scan_next(&s) && s.pos == 0);                      /* wraparound */
    CHECK(scan_skip(&s) && s.pos == 3);                      /* skip A -> D */
    CHECK(scan_skip(&s) == false);                           /* skip D -> all skipped */
    CHECK(scan_stop(&s) == 0);                               /* restore start */
    /* one-channel zone */
    CHECK(scan_start(&s, ch, 1, 0) == true);
    for (int i = 0; i < 3; i++) (void)scan_tick(&s, 0, 50);
    CHECK(scan_tick(&s, 60, 50) == SCAN_HOLD);
    CHECK(scan_skip(&s) == false);                           /* only channel skipped */
    CHECK(scan_stop(&s) == 0);
    printf(fails ? "FAILURES %d\n" : "all scanner tests passed\n", fails);
    return fails != 0;
}
