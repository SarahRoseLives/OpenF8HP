#include "../firmware/hello/zone_data.h"
#include <stdio.h>
#include <string.h>
int main(void) {
    int fails = 0;
    if (ZONE_COUNT < 2) { printf("FAIL: expected >=2 zones, got %u\n", ZONE_COUNT); fails++; }
    if (strcmp(zones[0].name, "DE REPEATERS")) { printf("FAIL: zone 0 name %s\n", zones[0].name); fails++; }
    if (zones[0].n != 25) { printf("FAIL: zone 0 n=%u want 25\n", zones[0].n); fails++; }
    for (unsigned z = 0; z < ZONE_COUNT; z++)
        for (unsigned i = 0; i < zones[z].n; i++)
            if (zones[z].ch[i].hz < 100000000u || zones[z].ch[i].hz > 999999000u) { printf("FAIL: bad hz\n"); fails++; }
    printf(fails ? "FAILURES %d\n" : "all zone tests passed\n", fails);
    return fails != 0;
}
