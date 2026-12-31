#include "../firmware/hello/dualwatch.h"
#include "../firmware/hello/zone_edit.h"
#include <stdio.h>
int main(void) {
    int fails = 0;
    DualWatchState d = {true, 0};
    if (dw_should_switch(&d)) { printf("FAIL: dw early\n"); fails++; }
    d.ticks = DW_HOLD_TICKS;
    if (!dw_should_switch(&d)) { printf("FAIL: dw hold\n"); fails++; }
    d.enabled = false;
    if (dw_should_switch(&d)) { printf("FAIL: dw off\n"); fails++; }
    uint8_t sk[4] = {0,0,0,0};
    if (!zone_skip_toggle(sk, 4, 1)) { printf("FAIL: skip on\n"); fails++; }
    if (zone_skip_toggle(sk, 4, 1)) { printf("FAIL: skip off\n"); fails++; }
    if (zone_skip_toggle(sk, 4, 9)) { printf("FAIL: skip oob\n"); fails++; }
    printf(fails ? "FAILURES %d\n" : "all dualwatch/zoneedit tests passed\n", fails);
    return fails != 0;
}
