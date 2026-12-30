#include "../firmware/hello/spectrum.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    SpecState st;
    spec_init(&st, 462000000u, 100000000u);
    assert(st.span == SPEC_SPAN_20M);
    assert(st.center_hz == 462000000u);           /* span fits, no clamp */
    assert(spec_bin_hz(SPEC_SPAN_2M) == 25000u);
    assert(spec_bin_hz(SPEC_SPAN_20M) == 250000u);
    assert(spec_bin_hz(SPEC_SPAN_200M) == 2500000u);
    /* col 0 centre = lo + bin/2; col 79 = hi - bin/2 */
    assert(spec_freq_for_col(&st, 0) == 452000000u + 125000u);
    assert(spec_freq_for_col(&st, 79) == 472000000u - 125000u);
    /* clamp: centre pulled into [min+half, MAX-half] */
    assert(spec_clamp_center(50000000u, SPEC_SPAN_20M, 100000000u) == 110000000u);
    assert(spec_clamp_center(999000000u, SPEC_SPAN_20M, 100000000u) == 989999000u);
    assert(spec_clamp_center(30000000u, SPEC_SPAN_2M, 30000000u) == 31000000u);
    /* shade: 0..15, saturates */
    assert(spec_shade(0) == 0);
    assert(spec_shade(255) == 15);
    assert(spec_shade(16) == 1);
    assert(spec_shade(240) == 15);
    /* peak hold + decay */
    uint8_t peak[SPEC_COLS] = {0}, lv[SPEC_COLS] = {0};
    lv[10] = 9; lv[20] = 3;
    spec_peak_update(peak, lv);
    assert(peak[10] == 9 && peak[20] == 3);
    lv[10] = 5; spec_peak_update(peak, lv);
    assert(peak[10] == 9);                       /* held, not lowered */
    spec_peak_decay(peak);
    assert(peak[10] == 8 && peak[20] == 2);
    /* strongest column */
    memset(lv, 0, sizeof lv);
    assert(spec_strongest_col(lv) == 0xFF);
    lv[40] = 12; lv[41] = 12;
    assert(spec_strongest_col(lv) == 40);        /* first max wins */
    puts("all spectrum tests passed");
    return 0;
}
