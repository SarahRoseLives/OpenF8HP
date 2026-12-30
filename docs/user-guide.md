# User Guide — OpenF8HP NRFB firmware

Firmware `scanner` branch (base: OpenF8HP, KDH bootloader preserved).
All settings marked **saved** are written to flash automatically a few
seconds after you change them. Everything else (scan skips, channel
edits) is session-only and is lost on power-off.

## Key names

| Key | Meaning |
|---|---|
| `SK1` / `SK2` | side keys (upper / lower) |
| `V/M` | the V/M key (also the scan key — there is no Band key) |
| `MENU` | Menu key |
| `EXIT` | Exit key |
| `A/B` | A/B key (VFO switch; in DTMF entry, the letter `A`) |
| `*`, `#` | star / hash |
| `PTT` | push-to-talk |

## Transmit / receive basics

- **PTT** transmits on the current VFO frequency. Release to receive.
- **A/B** switches between VFO A and VFO B.
- **↑ / ↓** step the VFO by the current step (default 12.5 kHz).
  With **DUAL WATCH** on, ↑/↓ steps the *displayed* VFO.
- **Digits, then `#`** punches in a frequency: type exactly 6 digits
  (MHz/kHz, e.g. `462562` = 462.562 MHz), then `#` to set it.
  `*` backspaces, `EXIT` cancels.
- **SK1** does whatever **SK1 KEY** is set to in the menu
  (default: cycle transmit power LOW → MID → HIGH).
- **SK2** starts DTMF entry (see below).
- **Battery**: shown as a percentage on the main screen. Calibrated
  on the real PA1 divider (raw 48 = empty, 70 = full).

## Menu

Press **MENU** from the main screen. **↑ / ↓** move the highlight,
**MENU** applies/changes the highlighted row, **EXIT** leaves the
menu. Rows:

| Row | What it does |
|---|---|
| `FREQUENCY` | MENU opens frequency punch-in (6 digits + `#`). |
| `POWER` | MENU cycles LOW → MID → HIGH. |
| `SQUELCH` | MENU cycles 0–9 (0 = open, 9 = tightest). |
| `CTCSS` | MENU opens tone select; ↑/↓ choose tone, MENU sets it, EXIT cancels. |
| `STEP` | MENU cycles 5.0 / 10.0 / 12.5 / 25.0 / 50.0 kHz. |
| `BACKLIGHT` | MENU cycles 30 s / 1 min / 90 s / 2 min timeout. |
| `KISS TNC` | MENU toggles ON/OFF (saves immediately). |
| `TRIM` | MENU opens ±ppm editor; ↑/↓ change by 5 ppm (range −50…+50), MENU saves, EXIT cancels. Retunes RX and TX. |
| `SK1 KEY` | MENU cycles PA → BEEP → SCAN. |
| `BEEP` | MENU toggles keypress beep (1000 Hz, 50 ms) ON/OFF. |
| `VOX` | MENU toggles voice-activated TX ON/OFF. |
| `RX EXT` | MENU toggles extended RX ON/OFF. |
| `FM TX TONES` | MENU toggles the 1750 Hz TX burst + roger beep ON/OFF. |
| `DUAL WATCH` | MENU toggles A/B alternation ON/OFF. |
| `EXIT` | MENU leaves the menu. |

## Scanner (V/M)

- **V/M** (idle screen) starts scanning the current zone. The display
  shows the zone name, channel name and frequency, and pauses
  (`HOLD`) on a signal above squelch.
- **SK1** temporarily skips the current channel for this scan only
  (no codeplug change).
- **SK2** switches to the next zone and restarts the scan there.
  Zones currently: **DE REPEATERS** (25 channels) and **ZONE 10**
  (3 channels).
- **↑ / ↓** step to the next / previous channel manually.
- **EXIT** or **V/M** stops the scan and returns to the starting
  channel. **PTT** during a scan stops the scan (receive-only —
  press V/M or EXIT first, then PTT to transmit).
- Stored scan exclusions are honoured. Channels skipped in the
  channel list (SK1 there) are excluded from the next scan.

## Channel list (`*`)

- **`#`** from the idle screen opens the list of all 115 programmed
  channels (codeplug order). The previewed channel is tuned live.
- **↑ / ↓** browse (hold to repeat). **Digits** punch in a channel
  number (shown as `CH> nnn`); `#` / **MENU** jumps to that codeplug
  index. **↑ / ↓** clears a pending number.
- **#** / **MENU** selects the highlighted channel (frequency set,
  full screen redrawn). **EXIT** cancels and restays on the original frequency.
- **SK1** toggles scan-skip for the highlighted channel (session only;
  affects the next scan).
- **SK2** nudges the highlighted channel's frequency by the current
  step (session only — the stored channel is not changed).

## Spectrum / waterfall (`*`)

- **`*`** from the idle screen opens the spectrum screen: 80 columns
  (25 kHz / 250 kHz / 2.5 MHz bins) swept with the fast tune path,
  RSSI shaded into a 16-colour waterfall (newest row at top, 52 rows).
- **↑ / ↓** move the centre by span/8 (clamped: 100 MHz floor, or
  30 MHz with RX EXT on; max 999.999 MHz).
- **SK1** cycles span 2 MHz → 20 MHz → 200 MHz.
- **SK2** centres on the strongest column of the last sweep.
- **EXIT** or **`*`** exits and restores the original frequency.
  **PTT** exits too (receive-only).

## DTMF transmit

- **SK2** (idle screen) opens DTMF entry. Digits, `*` and `#` append;
  **A/B** appends `A`.
- **`#` sends**: keys the transmitter on the current VFO and sends
  each digit as dual tones (100 ms per digit). **EXIT** cancels
  before sending. Up to 12 characters.

## Feature notes

- **TRIM**: corrects crystal error in software, ±50 ppm in 5 ppm
  steps. Applies to RX and TX.
- **RX EXT ON**: allows tuning down to 30.000 MHz (default floor is
  100 MHz). Maximum stays 999.999 MHz.
- **FM TX TONES ON**: sends a 1750 Hz burst on key-down and a roger
  beep on key-up.
- **DUAL WATCH ON**: alternates VFO A and VFO B every 500 ms when
  idle. PTT transmits on the displayed VFO.
- **VOX ON**: keys TX from the PA0/AFOUT microphone tap. Needs a
  bench check that the tap carries mic audio in TX.
- **BEEP ON**: every key press beeps (1000 Hz, 50 ms).

