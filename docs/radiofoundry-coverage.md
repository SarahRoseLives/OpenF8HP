# RadioFoundry coverage (NRFB)

Source: https://radiofoundry.org/features/ — inventory date: 2026-12-29
(checked against local fork `7af3d19`; full feature-ID inventory still to fetch).

| Feature | Status | Evidence |
|---|---|---|
| Scanner (single zone, keypad/display) | host-tested + compiled | `firmware/hello/scanner.h`, `tests/scanner_test.c` (empty/one-channel/all-skipped/wraparound/hold/resume/temp-skip/restore), `tools/gen_zone.py` from backup `0xB000` zone list. Bench: Band starts, SK1 temp-skips, Exit restores. |
| Multi-zone selection | not started | needs zone-name table `0xD000` |
| All other RadioFoundry features | not inventoried | fetch features page next |

## Milestone: scanner (2026-12-29)

Changed: `firmware/hello/scanner.h`, `firmware/hello/zone_data.h` (generated),
`firmware/hello/hello.c` (Band=0x10 start/stop, SK1=0x01 skip, Up/Down advance,
PTT stops scan RX-only, 30 ms settle, squelch hold), `tools/gen_zone.py`,
`tests/scanner_test.c`.
Build: `PATH=/usr/bin:$PATH make -C firmware/hello` — OK, 10 warnings (pre-existing).
Size: `.text 39788, .data 24, .bss 15563` (baseline 37116/22/15527): +2672 flash, +36 RAM.
Host: `gcc -Wall -Wextra -std=c11 -o /tmp/scanner_test tests/scanner_test.c && /tmp/scanner_test` — all passed.
Bench (not done, needs physical radio): flash `hello.kdhx`, press Band, verify
name+frequency display, hold on signal, SK1 skip, Exit restores starting channel.

## RadioFoundry matrix fetched 2026-12-29 (commit ef2dd345)

**BF-F8HP is not a RadioFoundry radio** (radios list has no F8HP; features
matrix columns are DM-32UV/DM-1701/DM-1801/DB25-D/MD-380/MD-UV380/MD-9600/
RT10/GD-88/D578UV/DM-36). NRFB-relevant features (FM, SUBTONE, VFO, SCAN,
BEEP, FM_TX_TONES, DTMF, RX_EXT, VOX, REF_TRIM, KEY_ASSIGN, CHANNEL_LIST,
ZONE_EDIT, CPS/HOSTLINK) are the target set; DMR/P25/NXDN/YSF/GPS/NET_*
are **unsupported** (no vocoder/DMR modem, no GPS, no USB on NRFB).

## Milestone: multi-zone (2026-12-29)

`0xB000` = (channel, zone) pairs, byte 2 = zone index. `tools/gen_zone.py`
groups by zone, dedups, drops <2-channel zones and empty records.
Zones: "DE REPEATERS" (25 ch) and "ZONE 10" (3 ch). SK2 cycles zone
during scan; zone name shown on scan screen. Host: `tests/zone_test.c`
passes. Build: `.text 40600, .data 26, .bss 15563`.
Bench: V/M start, SK2 switches zone.
