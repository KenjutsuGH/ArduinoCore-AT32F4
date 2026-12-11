# T007 F405_BASE

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | T006 |
| Model | opus, high effort |
| Branch | t007-f405-base |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | no |

## Goal
Groundwork for the WeAct AT32F405 48-pin core board (AT32F405CCT7: 216 MHz, 12 MHz crystal,
256 KB flash, 96+6 KB RAM) as a second board in this core. COMPILE-ONLY: the board has not arrived,
so nothing is tested on hardware and the F403A must keep working exactly as now.

## Background
- Board repo: `../WeActStudio_WeActStudio.AT32F405_48Pin_CoreBoard` (Doc: datasheet and reference
  manual; Hardware: schematic; Example/01-CDC: Artery's AT32F402/405 library, CMSIS, startup and
  linker files for GCC, `at32f402_405_conf.h` with HEXT 12 MHz).
- The current core keeps chip code in `system/` (F403A firmware library), `variants/AT32F403ACGU7/`
  and `cores/arduino/libcore/` (written against the F403A library: GPIO, timers, ADC, USART, I2C, SPI,
  EXINT, clock). The F405 has F4-style GPIO alternate-function muxing, a different PLL (from the
  library's `system_clock_config`), and a USB OTG FS (and HS) controller instead of the F403A's USBFS.

## Do
1. Plan first, in the report's "What was done": how the core will hold two families (per-family
   `system/` folder and include paths chosen by a `build.series`-style property; per-family libcore
   files or `#if` blocks). Pick the smallest change that keeps the F403A build byte-identical, and
   prove it (compare the F403A Blink and ClockCheck ELF before and after: same `.text` size and hash
   where possible).
2. Add the AT32F402/405 firmware library and CMSIS from the board repo's example (keep Artery's
   licence headers), a variant `AT32F405CCT7` (startup, linker script for 256 KB / 96 KB, pin map
   from the schematic: LED and button pins named in the report with the schematic page; give its
   `.preinit_array`, `.init_array` and `.fini_array` the `READONLY` keyword as T006 did), and a board
   entry "AT32F405CCT7 CoreBoard (WeAct)" with a CPU speed menu (216 default, plus lower speeds the
   reference manual allows; PLL values from Artery's clock code and the RM).
3. First stage of libcore for F405: clock, SysTick millis/micros/delay, GPIO digital I/O,
   `Serial` on a USART (pins from the schematic). Other features (ADC, PWM, I2C, SPI, USB, EXINT) may
   be compiled out for F405 with a clear `#error` or stub and a README table of what works.
4. Upload methods for F405: pyOCD needs a pack. If the board repo or Artery's site has the
   AT32F402_405 Keil pack, document where; do not download from unverified sources. dfu-util with the
   F405's DFU ID if the RM or Artery docs give it.

## Tests and checks
- F405: Blink and a Serial hello world compile with 0 warnings from new files, at every CPU speed.
- F403A: Blink and ClockCheck builds unchanged (step 1 proof).
- No hardware tests for F405. The report's "For Pieter to check by hand" lists what to run first
  when the board arrives (ClockCheck-style check over Serial, LED pin, upload method).

## Do not
- No release. Do not change F403A behaviour. Nothing from unverified download sites.

## Done when
- The F405 board compiles Blink and Serial at all its speeds, the F403A builds are unchanged, and the
  report lists what remains for hardware testing.
