#ifndef TRIM_H
#define TRIM_H
#include <stdint.h>

/* Reference trim: software ppm correction applied to every RF tune
 * (rf_rx / rf_rx_fast / rf_tx), so the crystal word 0x1A is untouched. */
#define TRIM_MIN_PPM (-50)
#define TRIM_MAX_PPM 50
#define TRIM_STEP_PPM 5

static inline int32_t trim_clamp(int32_t ppm) {
    if (ppm < TRIM_MIN_PPM) return TRIM_MIN_PPM;
    if (ppm > TRIM_MAX_PPM) return TRIM_MAX_PPM;
    return ppm;
}

static inline uint32_t trim_hz(uint32_t hz, int32_t ppm) {
    if (ppm == 0) return hz;
    /* hz*ppm overflows 32 bits; split into whole-MHz and remainder parts.
     * Each term fits in 32 bits, so no __aeabi_ldivmod is needed. */
    int32_t whole = (int32_t)(hz / 1000000u) * ppm;
    int32_t frac  = (int32_t)(((uint32_t)(hz % 1000000u) * (uint32_t)(ppm < 0 ? -ppm : ppm)) / 1000000u);
    if (ppm < 0) frac = -frac;
    int32_t v = (int32_t)hz + (whole + frac);
    return v < 0 ? 0 : (uint32_t)v;
}
#endif
