#include "../firmware/hello/battery.h"
#include <stdio.h>
int main(void) {
    int fails = 0;
    if (battery_pct_from_raw(0) != 0) { printf("FAIL: 0\n"); fails++; }
    if (battery_pct_from_raw(48) != 0) { printf("FAIL: 48 empty\n"); fails++; }
    if (battery_pct_from_raw(70) != 100) { printf("FAIL: 70 full\n"); fails++; }
    if (battery_pct_from_raw(4095) != 100) { printf("FAIL: stale 4095\n"); fails++; }
    if (battery_pct_from_raw(62) < 60 || battery_pct_from_raw(62) > 66) {
        printf("FAIL: 62 -> %u want ~63\n", battery_pct_from_raw(62)); fails++; }
    if (battery_median3(10, 90, 50) != 50) { printf("FAIL: median\n"); fails++; }
    if (battery_median3(62, 62, 62) != 62) { printf("FAIL: median eq\n"); fails++; }
    printf(fails ? "FAILURES %d\n" : "all battery tests passed\n", fails);
    return fails != 0;
}
