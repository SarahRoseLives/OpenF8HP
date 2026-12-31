#ifndef DTMF_H
#define DTMF_H
#include <stdint.h>
#include <stdbool.h>

/* DTMF pair for a key char, or false if not a DTMF key. */
static const uint16_t dtmf_row_hz[4] = {697, 770, 852, 941};
static const uint16_t dtmf_col_hz[4] = {1209, 1367, 1477, 1633};

static bool dtmf_pair(char c, uint16_t *row, uint16_t *col)
{
    int r, k;
    switch (c) {
    case '1': r = 0; k = 0; break;
    case '2': r = 0; k = 1; break;
    case '3': r = 0; k = 2; break;
    case 'A': r = 0; k = 3; break;
    case '4': r = 1; k = 0; break;
    case '5': r = 1; k = 1; break;
    case '6': r = 1; k = 2; break;
    case 'B': r = 1; k = 3; break;
    case '7': r = 2; k = 0; break;
    case '8': r = 2; k = 1; break;
    case '9': r = 2; k = 2; break;
    case 'C': r = 2; k = 3; break;
    case '*': r = 3; k = 0; break;
    case '0': r = 3; k = 1; break;
    case '#': r = 3; k = 2; break;
    case 'D': r = 3; k = 3; break;
    default: return false;
    }
    *row = dtmf_row_hz[r];
    *col = dtmf_col_hz[k];
    return true;
}

/* Tone word for reg 0x71: matches known points (1000->10324,
 * 1200->12389, 2200->22713). */
static uint16_t dtmf_tone_word(uint16_t hz)
{
    return (uint16_t)((uint32_t)hz * 103245u / 10000u);
}

#endif
