# OpenF8HP custom firmware — BF-F8HP Pro (NRFB)

## Project
Build custom firmware on top of SarahRoseLives/OpenF8HP (MIT) for the user's
BTECH BF-F8HP Pro (Baofeng H802, **NRFB** hardware variant, `.kdhx` firmware).
Working copy: this directory (clone of upstream main @ 3362d73, checked out
2026-12-26). Repo location/fork strategy: pending user decision.

## Upstream state (as of 2026-12-26)
- RE complete for: MCU AT32F413/415 (CM4F, 32K SRAM, 128K flash), app base
  `0x08001000`, 4 KiB KDH bootloader, `.kdhx` container (KDHT/RBGI XOR per
  1 KiB package, first/last 2 KiB plaintext), FD6818/B RF (SCN PB0, SCK PC5,
  SDA PC4, freq regs 0x38/0x39 = Hz/10), ST7735 160x128 LCD, keypad matrix
  (rows PB8-12 / cols PB2-5, shares LCD bus — serialize!), PTT PA10, CPS
  protocol (`PROGRAMBF5RTECHU`, codeplug XOR `" EIY"`), 64 KiB codeplug map.
- `firmware/hello`: working image on real hardware — VFO A/B, CTCSS menu,
  squelch, PA LOW/MID/HIGH, battery gauge, boot splash, persistent settings,
  RX 446 MHz + RSSI + voice, TX carrier/tone/mic voice. Builds with clang/lld.
- `firmware/tnc`: AFSK1200 KISS TNC — **TX confirmed** (APRS frame on 145.100);
  RX implemented in SW (PA0 ADC → correlator → NRZI → HDLC → KISS) but needs
  a hardware tap: FD6818 AFOUT → C1/R3 → PA0 (untested on hardware).
- `firmware/stub`: 4 KiB RAM stub → live reflash via `tools/flash_live.py`.
- Tools: backup/restore/read_eeprom, kdhx.py, kdh_bootloader.py,
  flash_kdhx.py, flash_live.py, screencap.py, buttons.py.
- No open upstream issues. One fork: Mindreadrr/OpenF8HP_scout (waterfall).
- Fallback flashers: FlintWave/flintwave-kdh-flasher (supports this exact
  model, V0.53 NRF/NRFB), IU0VYT (Windows, supports .kdhx).

## Hardware facts relevant to our features
- Radio **ships with built-in GPS/Beidou** (BTECH product page; GPS settings
  at codeplug 0x8000-0x807F). GPS UART identity unknown — USART1/2/3 + UART4
  are all IRQ-enabled candidates; must be probed on the unit.
- **No Bluetooth, no DMR** — analog FM/AM only. "Chat over DMR networks" is
  impossible on this radio; radio-to-radio packet chat is the feasible path.
- FD6818 freq registers writable → TX Doppler correction is feasible.
- TLE storage fits: 64 KiB codeplug space (mostly blank) and/or app flash
  (custom image ~32 KiB of 128 KiB).
- K1 2-pin accessory connector carries speaker/mic/PTT + programming; no
  confirmed spare UART pinout yet → host KISS interface needs a pin decision.
- Keypad rows share LCD data pins: all display writes and key scans must be
  serialized (upstream already does this).

## Feature mapping (user wishlist → build plan)
1. **NRFB bring-up** (prereq for everything): flash hello image on user's
   radio, confirm variant handling (NRFB chip ID 0x4829 vs NRF 0x4819;
   hello.c accepts both), verify RX/TX/mic/audio on NRFB.
2. **GPS driver**: find GPS UART, parse NMEA, display position. Unlocks 5+6.
3. **External packet apps**: KISS TNC over a spare UART (pin/UART decision
   needed); AFOUT tap soldering required for RX (TX-only works today).
4. **Radio-to-radio text chat**: message layer over the AFSK/AX.25 stack,
   both radios on this firmware.
5. **Satellite tracking**: TLE store + SGP4 + pass list + Doppler via live
   0x38/0x39 writes during TX.
6. **UI/QoL**: S-meter bar (RSSI already read), selectable boot screens,
   nearest-repeater sorting (needs repeater DB + GPS), band-plan offsets.

## Working notes
- Fork: https://github.com/itsasolid4fromme/OpenF8HP (pushed from forge clone;
  desktop1 has a clone at ~/src/OpenF8HP with clang/llvm-objcopy/pyserial 3.5).
- Build fix needed: upstream HEAD overflowed the Makefile SIZE cap
  (37042 > 36864). Fixed to 64 KiB in commit 98431d3. App region is 124 KiB,
  so 64 KiB cap is safe headroom. Build: `make -C firmware/hello` on desktop1.
- **Backup VERIFIED 2026-12-26**: work/backups/20261226T164615Z/ (raw +
  decoded + backup.json), sha256_raw=278bc4ab...61f622. Codeplug = US factory
  image (FRS/GMRS + 145.250/145.750/446.650/446.850 SIMPLEX, 2M CALL, MURS).
- **CPS protocol quirk (cost me a retry)**: after `PROGRAMBF5RTECHU` ACK, all
  three EXTRA magics must be sent and their responses consumed BEFORE any 'R'
  read works; otherwise reads silently return nothing. Also: radio must be in
  APP mode (KDH handshake OK = boot mode; CPS magic reply = app mode).
  Sending KDH cmd 0x45 (end) from boot mode reboots into app mode.
- hello.c already accepts both FD6818 chip IDs (0x4819 NRF / 0x4829 NRFB);
  mic tuning variants V00-V15 are indexed for manual selection via SK.
- GPS UART identity still unknown (USART1/2/3 + UART4 all IRQ-enabled in
  vendor image). Bring-up must probe which UART carries NMEA.
- Flash flow: KDH bootloader (SK1+SK2 at power-on) accepts .kdhx as-is;
  tools/flash_kdhx.py does dry-run by default, --write --yes to flash.
  Recovery = reflash via KDH; backup covers codeplug restore.

## Decisions pending (asked user 2026-12-26)
- (resolved) Flash via desktop1; milestone 1 = GPS + satellite; fork on GitHub.
- Next: NRFB bring-up flash of hello image (needs user to enter bootloader).
