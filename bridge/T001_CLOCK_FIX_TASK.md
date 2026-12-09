# T001 CLOCK_FIX

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | AT32_STM32duino T002 (same chip, register work already verified on hardware) |
| Model | opus, high effort |
| Branch | t001-clock-fix |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | no |

## Goal
Pieter's fork of the native AT32 Arduino core (AT32F403ACGU7, 8 MHz crystal) runs at the speed the
user picks, up to 240 MHz, and every timing function knows the real speed. This is the base for adding
the AT32F405 board later.

## Known faults (found in review, check them yourself)
- `boards.txt` hardcodes `build.f_cpu=80000000L`, but the default PLL menus give 8/2 x 60 = 240 MHz.
  `F_CPU` feeds `CYCLES_PER_MICROSECOND` (`cores/arduino/libcore/mcu_type.h`), so `micros()` and
  `delayMicroseconds()` (`libcore/delay.c`) are wrong by 3x, as are `pulseIn` (`libcore/Arduino.c`),
  the PWM limit (`libcore/pwm.c`) and the SPI clocks (`cores/arduino/SPI.cpp`, which uses F_CPU for all
  three SPIs; SPI1 is on APB2, SPI2/3 on APB1). `millis()` is right (it uses `system_core_clock`).
- The three PLL menus allow impossible settings: "HEXT div 1" or "HICK 48" with x60 asks for 480 MHz.
- `libcore/at32f403a_407_clock.c`: the HICK divider is set under `#elif F_PLL_CLOCK_SOURCE == 1`
  (HEXT); it belongs to source 0 (HICK).

## Do
1. Dev install first, before any change. Read the sketchbook folder from
   `~/.arduinoIDE/arduino-cli.yaml` (`directories.user`) and symlink this repo into
   `<sketchbook>/hardware/WeActStudio/at32f403a` (vendor/arch to match `package_at32_index.json`).
   The core expects the tool `xpack-arm-none-eabi-gcc`; check whether arduino-cli resolves it from the
   STM32 package's copy. If not, report the options and ask before installing anything. Compile the
   Blink example as the baseline and record its size. Note in the README how to undo the symlink.
2. Replace the `pll_clock_source`, `pll_mult` and `pll_output_range` menus with one menu
   "CPU speed": 240 (default), 216, 192, 144, 120, 72 MHz. Each option sets `build.f_cpu` and the
   existing `F_PLL_*` / `F_HEXT_DIV` defines: HEXT 8 MHz direct, multiplier = speed / 8, range GT72MHZ
   (LE72MHZ for 72). Keep the recipe defines in `platform.txt` working.
3. Fix the HICK `#elif` in the clock file. Keep Artery's switching order (auto step around the switch).
   Bus dividers stay AHB /1, APB1 /2, APB2 /2; confirm from the AT32F403A datasheet in
   `../WeActStudio_WeActStudio.BlackPill/Doc/AT32F403A/en/` that APB1 and APB2 at 120 MHz are within
   limits, and report it.
4. Make timing follow the real clock: `micros()`/`delayMicroseconds()` from `system_core_clock` (or a
   value cached at `Delay_Init()`), SPI clocks from `crm_clocks_freq_get()` per bus, and check the
   UART, I2C, timer and ADC code for any other `F_CPU` or fixed-clock assumption (list them).
5. Add `libraries/Generic_Examples/examples/01.Basics/ClockCheck` (or next to Blink): prints
   `system_core_clock` and the bus clocks from `crm_clocks_freq_get()` over Serial (USART1 PA9/PA10 is
   fine, say which in the sketch), checks `micros()` against `millis()` over 5 s, times a fixed busy
   loop, blinks PC13. Model it on `../AT32_STM32duino/examples/ClockCheck/ClockCheck.ino`.
6. README: the CPU speed menu, the dev install, and what changed.

## Tests and checks
- Compile Blink and ClockCheck at every speed with arduino-cli, 0 warnings from files you touched.
  Report sizes.
- Hardware, if Pieter has the ST-Link wired (GND, SWDIO, SWCLK; 3V3 only when USB is unplugged):
  flash ClockCheck at 240 and 72 with the pyOCD venv from AT32_STM32duino
  (`~/Library/Application Support/AT32_STM32duino/pyocd-venv`, patched pack, target `_at32f403acgu7`)
  from the command line, and read the Serial output (ask Pieter how USART1 is wired, or read
  `system_core_clock` over SWD as T004 did). Adding a pyOCD upload method to this core is NOT part
  of this task.

## Do not
- Do not touch `package_at32_index.json` URLs or versions, or create a release or tag.
- Do not add AT32F405 support (next task).
- Do not change the AT32_STM32duino repo.

## Done when
- The CPU speed menu shows in the IDE (after Tools > Reload Board Data), all speeds compile, and
  ClockCheck at 240 reports 240 MHz with micros matching millis (on hardware if wired, otherwise
  listed under "For Pieter to check by hand").
