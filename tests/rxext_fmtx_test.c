#include "../firmware/hello/rxext.h"
#include "../firmware/hello/fmtx.h"
#include <stdio.h>
int main(void) {
    int fails = 0;
    if (rxext_in_range(99999999u, false)) { printf("FAIL: 99MHz no ext\n"); fails++; }
    if (!rxext_in_range(100000000u, false)) { printf("FAIL: 100MHz no ext\n"); fails++; }
    if (!rxext_in_range(30000000u, true)) { printf("FAIL: 30MHz ext\n"); fails++; }
    if (rxext_in_range(29999999u, true)) { printf("FAIL: 29.9MHz ext\n"); fails++; }
    if (rxext_in_range(1000000000u, true)) { printf("FAIL: 1GHz ext\n"); fails++; }
    if (fmtx_burst_word() != 18067) { printf("FAIL: burst word %u\n", fmtx_burst_word()); fails++; }
    printf(fails ? "FAILURES %d\n" : "all rxext/fmtx tests passed\n", fails);
    return fails != 0;
}
