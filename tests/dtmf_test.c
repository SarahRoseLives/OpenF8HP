#include "../firmware/hello/dtmf.h"
#include <stdio.h>
int main(void)
{
    int fails = 0;
    uint16_t r, c;
    if (!dtmf_pair('5', &r, &c) || r != 770 || c != 1367) { printf("FAIL 5\n"); fails++; }
    if (!dtmf_pair('0', &r, &c) || r != 941 || c != 1367) { printf("FAIL 0\n"); fails++; }
    if (!dtmf_pair('*', &r, &c) || r != 941 || c != 1209) { printf("FAIL *\n"); fails++; }
    if (!dtmf_pair('#', &r, &c) || r != 941 || c != 1477) { printf("FAIL #\n"); fails++; }
    if (!dtmf_pair('A', &r, &c) || r != 697 || c != 1633) { printf("FAIL A\n"); fails++; }
    if (dtmf_pair('X', &r, &c) || dtmf_pair(' ', &r, &c)) { printf("FAIL invalid\n"); fails++; }
    if (dtmf_tone_word(1000) != 10324 || dtmf_tone_word(1200) != 12389) { printf("FAIL word\n"); fails++; }
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (dtmf_tone_word(dtmf_row_hz[i]) == dtmf_tone_word(dtmf_col_hz[j])) { printf("FAIL collide\n"); fails++; }
    printf(fails ? "FAILURES %d\n" : "all dtmf tests passed\n", fails);
    return fails != 0;
}
