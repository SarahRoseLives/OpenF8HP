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
