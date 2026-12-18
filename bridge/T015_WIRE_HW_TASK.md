# T015 WIRE_HW

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | T001, T007 |
| Model | opus, high effort |
| Branch | t015-wire-hw |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | no |

## Goal
`Wire` on the AT32F403A BlackPill uses the chip's hardware I2C instead of bit-banging, in master
mode, at 100 kHz and 400 kHz, at every CPU speed (72 to 240 MHz), with the standard Arduino Wire
API so common libraries (OLED, RTC, sensors) work unchanged. The F405 board keeps the current
software Wire for now.

## Background
- Today `cores/arduino/Wire.cpp` is a software (bit-bang) master from the Maple/Roger Clark core:
  `TwoWire Wire(WIRE_SCL_PIN, WIRE_SDA_PIN, WIRE_DELAY)`, pins PB6 SCL / PB7 SDA from
  `libcore/config/mcu_config.h`; API split over `WireBase.h/.cpp`.
- AT32F403A: 3 I2C peripherals. I2C1 on PB6/PB7 (remap PB8/PB9), I2C2 on PB10/PB11, all on APB1
  (sclk/2, so 36 to 120 MHz across the CPU speed menu). The I2C block is the F1-style one; Artery's
  firmware library and application notes describe the safe sequences (and an `i2c_application.c`
  helper in their examples). `../WeActStudio_WeActStudio.BlackPill/Tools/AT32/Artery_I2C_Timing_Configuration.zip`
  is Artery's timing tool (Windows) and may contain useful notes; do not run it.
- Clock code already exposes the real bus clocks (T001); use them, never a fixed number.

## Read first
- `cores/arduino/Wire.h`, `Wire.cpp`, `WireBase.h`, `WireBase.cpp`, `libcore/config/mcu_config.h`
- How `SPI.cpp` and `HardwareSerial.cpp` get bus clocks and select F403A vs F405 code
  (`AT32F402_405_SERIES`)
- Artery's F403A I2C driver headers in this repo (find them; do not guess the path) and any
  i2c application note or example you can find locally

## Do
1. Start by asking Pieter which I2C device(s) he can wire to PB6/PB7 (for example an SSD1306 OLED at
   0x3C, a DS3231 at 0x68 or a BME280 at 0x76), and whether the module has pull-ups. Use the answer for
   the hardware tests; if he has none, do the compile-only parts and stop before step 6 as PARTIAL.
2. Hardware `TwoWire` for the F403A: `begin()`, `beginTransmission`, `write`, `endTransmission(stop)`
   with the standard return codes (0 ok, 2 NACK on address, 3 NACK on data, 4 other, 5 timeout),
   `requestFrom` (including repeated start), `available`, `read`, `peek`, `setClock` (100000 and
   400000; clamp anything else to the nearest supported value and say so in the README), `end`.
   A timeout on every wait loop (no hang if the bus is stuck), and bus recovery (9 SCL pulses) in
   `begin()` when SDA is held low. Buffer size at least 32 bytes (`BUFFER_LENGTH`).
3. Instances: `Wire` = I2C1 on PB6/PB7. `Wire2` = I2C2 on PB10/PB11 (declared only on the F403A).
   Keep the bit-bang implementation available as `SoftWire` (any two pins) so old sketches that need
   other pins still have an option; its behaviour stays as today.
4. F405 board: unchanged (still the software Wire), so its build is unaffected. Guard with the
   existing series defines.
5. Example `libraries/Generic_Examples/examples/.../I2CScanner` (print found addresses over Serial).
6. Hardware tests on the BlackPill with Pieter's device: the scanner finds it at 100 kHz and 400 kHz,
   at 240 and 72 MHz; a read and write round trip on the device (a register write and read-back, or
   an OLED pattern Pieter can see); unplug the device mid-scan: no hang, error codes returned. Measure
   SCL frequency if Pieter has a logic analyser; otherwise check timing by bytes per second.
7. README: a short `Wire` section (pins, Wire2, speeds, SoftWire), and update the F403A feature list.

## Tests and checks
- CI green; 0 warnings. F405 images byte-identical to main (Wire untouched there).
- F403A Blink and ClockCheck images change only if they link Wire (they should not): check and report.
- Compile three common libraries' examples against the new Wire, if they are in Pieter's Arduino
  libraries folder (for example Adafruit SSD1306, RTClib, Adafruit BME280); list which ones compiled.

## Do not
- No I2C slave mode (separate task) and no DMA.
- No change to clocks, USB, SPI or upload methods. No release.

## Done when
- Hardware Wire works on the BlackPill with a real device at both speeds and both CPU extremes,
  without hangs on a missing device; SoftWire and the F405 build still work; CI green.
