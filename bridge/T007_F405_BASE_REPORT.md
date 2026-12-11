# T007 F405_BASE: report

| Field | Value |
| --- | --- |
| Result | DONE |
| Branch | t007-f405-base |
| Commits | see `git log --oneline --grep T007` |
| Pushed / merged | branch pushed, merged to main (`T007: merge t007-f405-base`), main pushed; header said ask, Pieter said yes to both. No release |
| Build | F405: 18 of 18 (Blink, HelloSerial, ClockCheck405 x 216/192/144/120/108/72 MHz), 0 warnings. F403A: 8 of 8, 0 warnings, `.bin` byte-identical to before |
| Tests | no test suite; compile checks below; no hardware (board not here) |
| Model used | opus (Opus 5.5), effort as launched |
| Installs | none |

## What was done
- Plan (smallest change): one shared `cores/arduino`. The F405 board's `build.extra_flags` adds `-DAT32F405CCT7 -DAT32F402_405_SERIES`; F403A-only files are wrapped in `#ifndef AT32F402_405_SERIES` (adc, pwm, timer, exti, rtc, wdg, hw i2c, extend_SRAM, F403A clock, usb/*.c, SPI, Tone, SoftwareSerial) and shared files pick headers with `#ifdef` (mcu_type.h, mcu_core.h/.c, syscalls.c, gpio.c/.h, Arduino.c, HardwareSerial.cpp, mcu_config.h). The F405 board overrides `compiler.FrameLib.c.flags` in boards.txt to point at `system/AT32F402_405`; platform.txt only gains `{build.clock_flags}` in the two compile recipes (empty for the F403A), defaults for the F403A PLL properties, and the `AT32PyOCD405` tool.
- Proof: F403A Blink and ClockCheck at 240/72 MHz, USB CDC and None, built before any change and after the last one: `.text` sizes (10144, 3732, 11740, 6776) and the SHA-256 of all 8 `.bin` images identical (ELF debug sections not compared; added lines move their line numbers).
- Library: Artery AT32F402/405 firmware library v2.1.5 and CMSIS from the board repo's 01-CDC example, verbatim with licence headers, in `system/AT32F402_405/Drivers`. `variants/AT32F405CCT7/FrameLib.a` built by the new `system/AT32F402_405/build_framelib.sh` (same flags as platform.txt; rebuilding gave the same SHA-256, 896a085e...).
- F405 sizes (flash / RAM bytes, same at all 6 speeds): Blink 4608 / 444, HelloSerial 6460 / 760, ClockCheck405 7860 / 760. Checked in the 72 and 192 MHz images that the PLL, LDO and flash values change with the menu. Negative checks: analogRead, analogWrite, tone, attachInterrupt and `#include <SPI.h>` stop with the message; a Wire sketch builds (0 warnings); HelloSerial builds on the F403A, CDC and None, 0 warnings.
- Variant `AT32F405CCT7`: Artery's startup (renamed `.S`) and `system_at32f402_405.c`, the template conf (HEXT 12 MHz), linker script 256 KB / 96 KB with T006's `READONLY` arrays, pin map from the schematic. Board "AT32F405CCT7 CoreBoard (WeAct)" with CPU speed 216 (default)/192/144/120/108/72 MHz.
- libcore F405: clock (`at32f402_405_clock.c`, Artery's sequence, PLL NS/FP/FU from the menu, `_Static_assert` on VCO 500-1000 MHz, F_CPU and USB 48 MHz; flash wait one per 32 MHz; LDO 1.3 V above 192 MHz), SysTick timing unchanged, GPIO, `Serial` USART1 PA9/PA10 and `Serial2` USART2 PA2/PA3 (MUX7, RM table 6-1). analogRead/analogWrite/attachInterrupt/tone stop the build with "... is not supported on the AT32F405 board yet"; SPI.h and SoftwareSerial.h `#error`. README section "AT32F405 board" with the feature table. New examples HelloSerial (both boards) and ClockCheck405.
- Pins (schematic `WeAct-AT32F405CxTx_Coreboard_V10 SchDoc.pdf`, one page): LED D1 on PC13 (zone A7, VDD33 - R1 - LED - PC13, lit when LOW); KEY SW2 on BOOT0 = PF11 (zone A4, to VDD33, R3 5.1k to GND, HIGH when pressed), as `USER_BTN`.

## Deviations from the task
- Upload: pyOCD method only. No AT32F402_405 pack on disk (the Keil5 add-on here, V2.1.2 from 2022, predates the F405); README says where to get it from Artery. The script looks up the target in the pack instead of guessing its name. No DFU method: the RM, datasheet and Artery's DFU manual (PM0006) give no USB VID/PID for the F405 bootloader.
- RAM 96 KB as asked; the chip has 102 KB contiguous when SRAM parity check is off (RM 2.3). Artery's own script uses 102 KB.
- Speeds: 108 MHz added (an even FP from the same VCO). Soft-float ABI kept, as on the F403A.
- The STATUS row was set to IN PROGRESS late (after the work started), not at step 5.

## Failed commands
- `python3` read-modify-write adding the guard to `cores/arduino/usb/*.c`: rewrote the whole files (CRLF to LF, 900+ line diffs). Cause: text mode with default newline handling. Fix: `git checkout` the five files, then edit in binary mode keeping each file's `\r\n`.

## Questions for Chat
None.

## For Pieter to check by hand
- When the board arrives: get the AT32F402_405 pack from Artery, copy it to `~/Library/Application Support/AT32_STM32duino/packs/`, check its RAM size against the chip, then upload ClockCheck405 at 216 MHz (pyOCD, ST-Link on SWDIO/SWCLK). With a USB-serial adapter on PA9/PA10 (115200): clocks 216/216/216/108 MHz, PLL HEXT NS 72 MS 1 FP 4 FU 18, LDO 1.3 V, 6 wait states, cycles/s about 216000000, micros - millis near 0. Repeat at 72 MHz.
- LED on PC13 blinks once a second; KEY reads 1 while held.
- Board in boot mode (hold KEY, tap reset): `dfu-util -l` and note the USB ID for a DFU method.

## Suggested next task
F405 stage 2 after the hardware check: ADC, PWM (timer table from RM 6), EXINT, SPI, then USB CDC on OTGHS1.
