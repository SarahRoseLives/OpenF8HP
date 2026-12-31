#include "../firmware/hello/trim.h"
#include "../firmware/hello/vox.h"
#include <stdio.h>
int main(void) {
    int fails = 0;
    if (trim_hz(145000000u, 0) != 145000000u) { printf("FAIL: 0 ppm\n"); fails++; }
    if (trim_hz(100000000u, 1000) != 100100000u) { printf("FAIL: +1000ppm\n"); fails++; }
    if (trim_hz(100000000u, -1000) != 99900000u) { printf("FAIL: -1000ppm\n"); fails++; }
    if (trim_clamp(999) != 50 || trim_clamp(-999) != -50) { printf("FAIL: clamp\n"); fails++; }
    VoxState v = {false, 0};
    if (vox_should_key(&v, 199)) { printf("FAIL: vox on low\n"); fails++; }
    if (!vox_should_key(&v, 200)) { printf("FAIL: vox on high\n"); fails++; }
    v.active = true;
    if (!vox_should_key(&v, 150)) { printf("FAIL: vox hold\n"); fails++; }
    if (vox_should_drop(&v, 150)) { printf("FAIL: drop high\n"); fails++; }
    if (!vox_should_drop(&v, 50)) { printf("FAIL: drop low\n"); fails++; }
    printf(fails ? "FAILURES %d\n" : "all trim/vox tests passed\n", fails);
    return fails != 0;
}
