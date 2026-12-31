#include "../firmware/hello/beep.h"
#include <stdio.h>
int main(void) {
    int fails = 0;
    if (beep_tone_word() != 10324u) { printf("FAIL: beep word %u want 10324\n", beep_tone_word()); fails++; }
    if (BEEP_MS == 0 || BEEP_MS > 200) { printf("FAIL: BEEP_MS %u\n", BEEP_MS); fails++; }
    printf(fails ? "FAILURES %d\n" : "all beep tests passed\n", fails);
    return fails != 0;
}
