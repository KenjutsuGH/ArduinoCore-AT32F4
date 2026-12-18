# ArduinoCore-AT32F4

[![Build](https://github.com/KenjutsuGH/ArduinoCore-AT32F4/actions/workflows/build.yml/badge.svg)](https://github.com/KenjutsuGH/ArduinoCore-AT32F4/actions/workflows/build.yml)

## Introduction

A maintained community Arduino core for two WeAct Studio boards: the **AT32F403A BlackPill**
(AT32F403ACGU7) and the **AT32F405 CoreBoard** (AT32F405CCT7). It is based on WeAct Studio's
original core ([WeActStudio/ArduinoCore-AT32F4](https://github.com/WeActStudio/ArduinoCore-AT32F4))
and is maintained by KenjutsuGH. It is not an official WeAct Studio or Artery release.

Its packager name is **KenjutsuGH** and its architecture **at32**, so board IDs (FQBNs) read
`KenjutsuGH:at32:<board>`, for example `KenjutsuGH:at32:WeActStudioAT32F4` for the BlackPill and
`KenjutsuGH:at32:AT32F405CoreBoard` for the F405 board. Every push is compiled for both boards by
the Build check above. Licences: see `LICENSE` (LGPL-2.1) and `NOTICE` (what each part is under).

### Moving from the WeActStudio package

Releases up to 0.1.0 install from the Boards Manager as **WeActStudio** (`WeActStudio:at32f403a:...`,
listed as "AT32F403ACGU7 Core Board"). **From 0.2.0** the core installs as **KenjutsuGH**
(`KenjutsuGH:at32:...`, listed as "AT32 Boards (KenjutsuGH community core)") from the same Boards
Manager URL. The old package stays in the index, so existing installs keep working, but it gets no
new releases. To move:

1. Install the new **KenjutsuGH** platform in **Tools** -> **Boards Manager** (search for **AT32**).
2. Remove the old **WeActStudio** platform there, so the IDE does not list the BlackPill twice.
3. Reselect your board (**Tools** -> **Board**), and change `-b` in any `arduino-cli` command or
   script, because the board ID has changed. Sketches need no change.

## What's new in 0.3.0

- **Hardware I2C**: on the BlackPill, `Wire` (PB6 SCL, PB7 SDA) now uses the chip's I2C peripheral, and
  there is a second bus, `Wire2` (PB10 SCL, PB11 SDA). Every wait has a time limit, so a missing or
  stuck device does not hang the sketch. The old software master is still there as `SoftWire`. New
  example **02.Wire** -> **I2CScanner**. See "Wire (I2C)".
- **Libraries**: `BitOrder` and `SPI.transfer(buffer, count)` are there, unused data is dropped from the
  build, and `ARDUINO_ARCH_AT32` is defined. Adafruit SSD1306 (with BusIO) and U8g2 now build and run;
  RTClib compiles. See "SPI" and "Libraries".
- **SPI transaction fix**: a `transfer()` after `endTransaction()` no longer hangs, because only `end()`
  switches SPI off now. Transfer, read and write calls on an SPI that is off do nothing. An invalid
  `setDataMode()` value no longer leaves SPI switched off.

### Changes that can affect sketches

- `Wire` on the BlackPill is now **hardware I2C**. It is master only, on PB6/PB7, and needs pull-up
  resistors. For the old bit-bang master, or for other pins, use `SoftWire`.
- `LSBFIRST` and `MSBFIRST` are now values of an enum, not macros, so `#ifdef MSBFIRST` is now false.
- `Arduino.h` includes `<math.h>`, so global names such as `y0`, `y1`, `j0` or `yn` in a sketch now
  clash with the maths functions of the same name. Rename them.
- The build now uses `-fdata-sections`, so every image differs from the 0.2.1 one.

The AT32F405 board is still a preview. On it, `Wire` is still the software master.

## What's new in 0.2.1

- **pyOCD setup script in the package**: `tools/pyocd_setup.sh` now ships with the Boards Manager
  install, so the one-time pyOCD setup can be run from the installed core (see "AT32 pyOCD").
  Before 0.2.1 it was only in the repository.
- **AT32F405 pack choice**: `tools/pyocd_upload_f405.sh` now takes the Artery pack with the highest
  version number (so 2.1.10 beats 2.1.7), the same way the F403A script does. The F405 board is still
  a preview and has not been tested on hardware.
- Nothing else changed: the F403A images are identical to 0.2.0.

## What's new in 0.2.0

- **New package**: installs as **KenjutsuGH:at32** ("AT32 Boards (KenjutsuGH community core)"), with
  its own toolchain entries. See "Moving from the WeActStudio package".
- **Board names**: the BlackPill is now listed as **AT32F403ACGU7 BlackPill (WeAct)** (it was
  "AT32F403ACGU7 BlackPill Boards"). Its board ID stays `WeActStudioAT32F4`, so the build is unchanged.
- **AT32F405 CoreBoard (preview)**: a second board, **AT32F405CCT7 CoreBoard (WeAct)**. It compiles,
  but has **not been tested on hardware** yet. See "AT32F405 board" for what works and what does not.
- **No linker warnings**: the two gcc 13.2.1 linker warnings of 0.1.0 are gone (the `_link` stub warning
  and the "LOAD segment with RWX permissions" warning). Images are 68 bytes smaller; behaviour is
  unchanged (checked on hardware).
- **AT32F405 upload methods**: pyOCD and dfu-util (DFU bootloader, KEY button as BOOT0). See
  "AT32F405 board".
- **Licences**: `LICENSE` (LGPL-2.1) and `NOTICE` list what each part of the core is under.

## What's new in 0.1.0

- **CPU speed menu** (Tools > CPU speed): 240 MHz (default), 216, 192, 144, 120 or 72 MHz, all from the
  8 MHz crystal. See "CPU speed menu".
- **Timing fixes**: `F_CPU`, `micros()`, `delayMicroseconds()`, `pulseIn()` and the PWM limit follow the
  chosen clock; `micros()` no longer jumps back by 1 ms.
- **SPI rounding**: `SPIClass::setClock()` rounds the divider up, so the SPI clock never exceeds the
  request, and SPI clocks come from the real bus clocks.
- **Upload with pyOCD and dfu-util**: two new methods, **AT32 pyOCD (ST-Link/DAPLink)** (the default,
  native on Apple silicon) and **AT32 dfu-util (DFU bootloader)**. See "AT32 pyOCD" and "AT32 dfu-util".
- **USB CDC Serial** over the USB-C port (Tools > USB, on by default). See "USB menu".
- **Port recognition**: the IDE and `arduino-cli board list` name the USB port (VID 2E3C, PID 5740).
- **Toolchain**: the core now uses `xpack-arm-none-eabi-gcc` 13.2.1-1.1, and the index has a native
  Apple silicon (`arm64-apple-darwin`) entry for it.

**The pyOCD upload method needs a one-time setup that the Boards Manager install does not do.** The
other methods work straight after the install. See "AT32 pyOCD" below for the steps.

### Changes for macOS M1

This fork includes the following changes specifically for macOS M1:

- Addition of the ARM64 version of the GCC compiler (`xpack-arm-none-eabi-gcc-13.2.1-1.1-darwin-arm64` since
  0.1.0, `11.2.1-1.2` in 0.0.9), listed under the index's `arm64-apple-darwin` host.
- Inclusion of the Artery OpenOCD port, which provides versions for Windows, Linux, and macOS.
- Addition of a shell script for the Artery ISP Console upload method. This script prints a message indicating that this upload method is currently not available for macOS.

### Supported Upload Methods

The following upload methods are supported:

- **AT32 pyOCD (ST-Link/DAPLink)**: native on Apple silicon, no Rosetta, no serial port needed. This is the first entry in the menu, so it is the default.
- **AT32 dfu-util (DFU bootloader)**: over the board's own USB-C port, no debug probe needed.
- OpenOCD via a DAPLink adapter.
- OpenOCD via a ST-Link adapter

For testing purposes, the [WeActStudio Mini Debugger](https://github.com/WeActStudio/WeActStudio.MiniDebugger) (ST-Link STM32F103CBT6 and DAPLink APM32F103CBT6) was used.

### Adding the Core to Arduino

To add the core to Arduino, follow these steps:

1. Add the following URL to the Arduino Boards Manager:
 
`https://raw.githubusercontent.com/KenjutsuGH/ArduinoCore-AT32F4/main/package_at32_index.json`

2. Proceed to **Tools** -> **Boards Manager** in the Arduino IDE, search for **AT32** and install
   **AT32 Boards (KenjutsuGH community core)**. (The older "AT32F403ACGU7 Core Board" entry is the
   WeActStudio package, kept for existing installs; see "Moving from the WeActStudio package".)

<img src="images/BoardsManagerAT32.png" alt="Boards Manager" width="400">

3. After the installation is complete, select **AT32F403ACGU7 BlackPill (WeAct)** or
   **AT32F405CCT7 CoreBoard (WeAct)** under **Tools** -> **Board**.

<img src="images/BoardSelected.png" alt="Select Board" width="602">

## Uploading a sketch

For the purpose of this demonstration, navigate to **Files** -> **Examples** -> **01.Basics** -> **Blink**. Under the **Tools** menu, the following upload methods are available:

<img src="images/UploadMethods.png" alt="Upload methods" width="628">

- The default option, **AT32 pyOCD (ST-Link/DAPLink)**, flashes over SWD with [pyOCD](https://pyocd.io), so it needs an ST-Link or DAPLink adapter. See "AT32 pyOCD" below for the one-time setup.
- **AT32 dfu-util (DFU bootloader)** flashes through the chip's USB DFU bootloader. See "AT32 dfu-util" below.
- **Artery DFU ISP** is currently not supported on macOS and will produce the following error when attempting to upload to the board:

<img src="images/DFU.png" alt="Artery DFU ISP" width="70%" height="70%">

- The next option is **Artery OpenOCD DAPLink**. Ensure that the DAPLink adapter is correctly connected to the AT32F4 board before proceeding with the upload. Now the upload should proceed as expected:

<img src="images/OpenOCD.png" alt="Artery OpenOCD DAPLink" width="70%" height="70%">
 
- The next option is **Artery OpenOCD ST-Link**. Ensure that the ST-Link adapter is correctly connected to the AT32F4 board before proceeding with the upload. Now the upload should proceed as expected:

<img src="images/OpenOCD_STLink.png" alt="Artery OpenOCD ST-Link" width="70%" height="70%"> 


### AT32 pyOCD (ST-Link/DAPLink)

`tools/pyocd_upload.sh` flashes `<sketch>.hex` to the AT32F403ACGU7 (pyOCD target `_at32f403acgu7`),
and `tools/pyocd_upload_f405.sh` does the same for the AT32F405 board. Both need a one-time setup.

**One-time setup** (macOS and Linux; needs Python 3 and an internet connection for pyOCD itself):

1. Download Artery's Keil5 AT32MCU add-on from [www.arterytek.com](https://www.arterytek.com): open the
   AT32F405 or AT32F403A product page, then **Resource** -> **Pack**, and take **"2_Keil 5"**.
2. Run `tools/pyocd_setup.sh` with the downloaded zip (the unzipped folder or a single `.pack` work too).
   For a Boards Manager install on macOS (0.3.0 shown; use the version you have installed):

   ```bash
   sh ~/Library/Arduino15/packages/KenjutsuGH/hardware/at32/0.3.0/tools/pyocd_setup.sh <add-on>
   ```

   For the development install (see "Development install"):

   ```bash
   sh ~/Documents/Arduino/hardware/KenjutsuGH/at32/tools/pyocd_setup.sh <add-on>
   ```

`pyocd_setup.sh` ships with the Boards Manager install from 0.2.1. In 0.2.0 it is not part of the
package; run it from a clone of this repository there (`sh tools/pyocd_setup.sh <add-on>`).

The script installs pyOCD 0.46.1 in its own Python venv and copies the newest F403A and F405 packs
from the add-on. It can be run again at any time. Older F403A packs (2.0.9) list 224 KB of SRAM
while the chip has 96 KB, which makes the first flash write fault, so the script makes a corrected
copy (`*.ram96.pack`); newer packs (2.2.5) are already correct and are copied as they are.

Everything goes into `~/Library/Application Support/AT32_STM32duino` (Linux:
`~/.local/share/AT32_STM32duino`); the folder keeps this older name so that existing setups keep
working. Set `AT32_PYOCD_HOME` to use another folder, both for the setup and for the upload.

Wiring (ST-Link or DAPLink to the board's SWD pins): SWDIO, SWCLK and GND. Connect the adapter's 3V3
**only when the board's USB-C is unplugged**; with USB plugged in, leave 3V3 off so two supplies do not meet.
No serial port is selected or needed. `arduino-cli upload -b KenjutsuGH:at32:WeActStudioAT32F4:upload_method=AT32pyOCD ...`
works too (tested with arduino-cli 1.6.0).

### AT32 dfu-util (DFU bootloader)

`tools/dfu_upload.sh` flashes `<sketch>.bin` to 0x08000000 with `dfu-util` (device `2e3c:df11`) and then
leaves DFU mode so the sketch starts. It uses `dfu-util` from your `PATH` (`brew install dfu-util`), or
the copy in the STM32 boards package (`~/Library/Arduino15/packages/STMicroelectronics/tools/STM32Tools/<version>/macosx/dfu-util`).

Enter DFU mode before uploading (AT32F403A BlackPill; for the AT32F405 board, where BOOT0 is the
**KEY** button, see "AT32F405 board"):

1. Plug the board's own USB-C port into the computer (data cable; adapter 3V3 unplugged).
2. Hold **BOOT0**.
3. Tap **NRST**.
4. Release **BOOT0**.

`dfu-util -l` should now list `[2e3c:df11]`. If it does not, the script says so and uploads nothing.
`dfu-util` may print `dfuERROR ... firmware is corrupt` while it clears the bootloader's state; it
recovers and the download continues. Only the flash at 0x08000000 is written, never the option bytes.

## CPU speed menu

<img src="images/CpuSpeed.png" alt="CPU speed menu" width="494">

**Tools** -> **CPU speed** picks the clock: **240 MHz** (default), 216, 192, 144, 120 or 72 MHz.
It replaces the three PLL menus (`pll_clock_source`, `pll_mult`, `pll_output_range`), which
allowed settings the chip cannot run (for example 480 MHz).

Every speed uses the board's 8 MHz crystal (HEXT) straight into the PLL, with
multiplier = speed / 8. AHB runs at the CPU clock; APB1 and APB2 run at half of it, so at
240 MHz both buses are at 120 MHz, the maximum in the AT32F403A datasheet (DS V2.01,
fPCLK1 and fPCLK2). The ADC clock is APB2 / 8 (15 MHz at 240 MHz, limit 28 MHz).

What changed so timing follows the menu:

- `F_CPU` now comes from the menu instead of a fixed 80 MHz.
- `micros()` and `delayMicroseconds()` use the real core clock (`system_core_clock`, read at
  start-up), not `F_CPU`. `micros()` no longer jumps back by 1 ms when the SysTick interrupt
  lands between its two reads.
- `pulseIn()` uses `system_core_clock`.
- SPI clocks come from the real bus clocks: SPI1 from APB2, SPI2 and SPI3 from APB1.
  `SPIClass::setClock()` rounds the divider up, so the SPI clock never exceeds the request
  (4 MHz on a 120 MHz bus gives 3.75 MHz, not 7.5 MHz).
- The PWM frequency limit uses the timer clock instead of `F_CPU`.
- The HICK divider in `at32f403a_407_clock.c` is now set when the PLL source is HICK (it was
  set for HEXT by mistake). The menu always uses HEXT.

`millis()`, the USARTs, the timers and `tone()` already read the clocks from the chip and
needed no change. The hardware `Wire` (see "Wire (I2C)") reads the APB1 clock the same way.

To check a board, open **File** -> **Examples** -> **01.Basics** -> **ClockCheck**. It prints the
clocks over `Serial` (see "USB menu"), compares `micros()` with `millis()` over 5 s, times a busy
loop and blinks PC13.

## USB menu (Serial over USB)

**Tools** -> **USB** picks what `Serial` is:

| USB menu | `Serial` | `Serial1` |
| --- | --- | --- |
| **CDC (Serial over USB)** (default) | the board's USB-C port | USART1 (TX PA9, RX PA10) |
| **None (Serial = USART1 PA9/PA10)** | USART1 (TX PA9, RX PA10), as before | the same USART1 |

With CDC, no USB-serial adapter is needed. The board appears as a USB serial port
(`/dev/cu.usbmodem<serial>1` on a Mac, no driver needed) named "AT32F403A BlackPill", with
Artery's virtual COM port IDs (VID `2E3C`, PID `5740`). Pick that port in the Serial Monitor.
The IDE and `arduino-cli board list` recognise these IDs and name the port "AT32F403ACGU7 BlackPill (WeAct)".
`Serial2` to `Serial8` are unchanged.

How `Serial` behaves over USB:

- USB starts before `setup()`, so the port is there even if the sketch never calls `Serial.begin()`.
  `Serial.begin(baud)` does nothing; the baud rate does not matter over USB (`Serial.baud()` returns
  the one the host program set).
- `if (Serial)` (or `while (!Serial)`) is true once a program on the computer has the port open
  (DTR set). `Serial.dtr()` and `Serial.rts()` read the two lines.
- `Serial.write()` never blocks for long: it holds up to 512 bytes. When nobody reads the port and
  the buffer is full, it waits 100 ms once, then drops output until the host reads again. Output from
  before the port was opened is lost beyond those 512 bytes, so a sketch that prints once at start-up
  should wait for `Serial` first, as ClockCheck does (`while (!Serial && millis() < 10000) {}`).
- `Serial.flush()` waits until the computer has taken everything written.
- Incoming data waits in a 256-byte buffer; when it is full the computer is held off, so no bytes are
  lost if the sketch reads slowly. Tested with a 1 MB echo at every CPU speed: no lost or changed bytes
  (about 330 kB/s each way at 72 MHz, 576 kB/s at 192 MHz and above).

USB needs a 48 MHz clock. The PLL divider for USB goes to /4 at most, so 192 (/4), 144 (/3),
120 (/2.5) and 72 MHz (/1.5) divide the PLL; 240 and 216 MHz use the chip's internal 48 MHz
oscillator (HICK), which the ACC unit keeps trimmed against the computer's 1 ms USB frames.

The USB stack is Artery's (`cores/arduino/usb`, from the AT32F403A_407 firmware library V2.0.9, with
Artery's licence headers kept). Changes there are marked "T003": DTR and RTS are kept for `Serial`,
the product string names the board, and `usb_conf.h` replaces the driver's two endpoint-flag clear
macros with race-free ones (the originals could lose a transfer under load and stall the port).
The USB interrupt is remapped to `USBFS_MAPL_IRQn`, so it does not share a line with CAN1.

Uploading is not affected: the pyOCD method does not use a serial port, and DFU uses the chip's
bootloader. The sketch's own USB port goes away while a new sketch is flashed and comes back when it
starts.

## SPI

On the BlackPill (not yet on the AT32F405 board), `#include <SPI.h>` gives a polled SPI master:

| Object | SCK | MISO | MOSI | Peripheral |
| --- | --- | --- | --- | --- |
| `SPI` | PA5 | PA6 | PA7 | SPI1 |
| `SPI_2` | PB13 | PB14 | PB15 | SPI2 |
| `SPI_3` | PB3 | PB4 | PB5 | SPI3 |

Chip select is the sketch's job. The standard Arduino calls that libraries expect are there:

- `BitOrder` is a type, with the values `MSBFIRST` and `LSBFIRST` (before, they were plain numbers).
  `setBitOrder()` and `SPISettings` take either the type or a number.
- `SPI.transfer(buffer, count)` sends `count` bytes and overwrites the buffer with the bytes received
  (full duplex, in place, 8-bit frames). Tested with MOSI wired to MISO on `SPI`, at requests from
  1 to 30 MHz, all four modes and both bit orders.
- `transfer()` works inside a transaction, after `endTransaction()`, and after `begin()` without
  transactions. Only `end()` switches SPI off. After `end()`, and before `begin()`, the transfer,
  read and write calls do nothing (those that return data return 0).

## Libraries

Tested on the BlackPill with an SSD1306 128x64 OLED on `Wire` (PB6/PB7):

| Library | Version | Result |
| --- | --- | --- |
| Adafruit SSD1306 (with Adafruit GFX and BusIO 1.17.4) | 2.5.18 | `ssd1306_128x64_i2c` (address 0x3C) runs; `ssd1306_128x64_spi` compiles |
| U8g2 | 2.36.19 | `full_buffer/HelloWorld` runs on hardware I2C; the hardware SPI constructor compiles |
| RTClib | 2.1.4 | `ds3231` compiles (no clock module to run it) |

The core does three things that libraries like these need: `Arduino.h` includes `<math.h>`, the
build drops unused data as well as unused code (`-fdata-sections`, without which U8g2's fonts do not
fit), and `ARDUINO_ARCH_AT32` is defined, so a sketch or library can tell this core apart.

## Wire (I2C)

On the BlackPill, `Wire` uses the chip's hardware I2C with the standard Arduino Wire API, so
libraries that take a `TwoWire` work unchanged:

| Object | SCL | SDA | Peripheral |
| --- | --- | --- | --- |
| `Wire` | PB6 | PB7 | I2C1 |
| `Wire2` | PB10 | PB11 | I2C2 |

- **Master only**, polled (no slave mode, no DMA). `begin()`, `end()`, `beginTransmission()`,
  `write()`, `endTransmission()`, `requestFrom()`, `available()`, `read()`, `peek()`, `setClock()`.
- **Speed**: `setClock(100000)` (the default) or `setClock(400000)`. Any other value goes to the
  nearer of the two: up to 250000 gives 100 kHz, above that 400 kHz. The I2C clock comes from APB1,
  so it is the same at every CPU speed. Measured with an SSD1306: about 97 to 99 kHz and 369 to
  389 kHz effective, gaps between transfers included, at 72 and 240 MHz.
- **Buffers**: 32 bytes (`BUFFER_LENGTH`) for a write and for a read. Writing more makes
  `endTransmission()` return 1 and send nothing; `requestFrom()` reads at most 32 bytes.
- **Results** of `endTransmission()`: 0 sent, 1 too long for the buffer, 2 no answer to the address
  (NACK), 3 NACK on data, 4 other error (bus error, lost arbitration, `begin()` not called),
  5 timeout. `requestFrom()` returns the number of bytes read, 0 on any error.
- **Repeated start**: `endTransmission(false)` keeps the bus, and the next `requestFrom()` (or
  write) starts with a repeated START, as register reads need. A read always ends with a STOP.
- **No hang on a stuck or missing bus**: every wait gives up after 25 ms. After a timeout, bus error
  or lost arbitration the I2C block is reset and the bus is freed (as in `begin()`: if a device holds
  SDA low, up to 9 SCL pulses and a STOP), so the next call starts clean. With the device unplugged,
  each call returns 5 after 25 to 35 ms and works again once it is plugged back.
- The bus needs **pull-up resistors** on SCL and SDA (most breakout boards have them; otherwise
  4.7 kohm to 3.3 V). Do not call `Wire` from an interrupt: its timeout counts with `millis()`.

**SoftWire**: the software (bit-bang) master that was `Wire` before is still there, on any two pins,
with the same behaviour and API as before:

```cpp
#include <SoftWire.h>
SoftWire myWire(PA1, PA0);   // SCL, SDA
```

**Example**: **File** -> **Examples** -> **02.Wire** -> **I2CScanner** lists the devices on `Wire`
at 100 and 400 kHz every 5 s.

**Libraries**: display and sensor libraries that use `Wire` work; see "Libraries" below.

On the AT32F405 board `Wire` is still the software master on PB6/PB7 (see "AT32F405 board").

## EEPROM

On the BlackPill, `#include <EEPROM.h>` gives 4 KB of EEPROM (`EEPROM.length()` is 4096), emulated in
flash. It has the standard Arduino API: `read()`, `write()`, `update()`, `get()`, `put()`, `length()`,
`EEPROM[i]` and the `begin()`/`end()` iterators. A blank EEPROM reads 255 (0xFF).

- **Where**: the top 24 KB of flash, 0x080FA000 to 0x080FFFFF (twelve 2 KB sectors in bank 2). The
  linker script ends the sketch area at 1000 KB, and the upload limit (`upload.maximum_size`) is
  1024000 bytes to match, so a sketch can never overlap it. Sketches that do not use EEPROM are
  unchanged.
- **Survives** a reset, a power loss and a new upload. The **AT32 pyOCD** and **AT32 dfu-util** methods
  erase only the sectors the new sketch occupies (tested: the 24 KB stayed byte-identical). The
  OpenOCD and Artery ISP methods were not tested.
- **When writes are stored**: `write()`, `update()`, `put()` and `EEPROM[i] = v` store at once, as on
  an AVR, and `put()` stores the whole object in one step. After `EEPROM.begin(n)` (ESP style; `n` is
  accepted but the size stays 4096), changes stay in RAM until `EEPROM.commit()` (or `EEPROM.end()`),
  which stores them all in one step.
- **Power loss**: during a write, `put()` or `commit()` the EEPROM keeps either all of the old data
  of that call or all of the new data, never a mix.
- **Wear**: writing a byte with the value it already holds does nothing, so `update()` in a loop
  never wears the flash (10 000 calls: no flash write). Each changed byte adds a 4-byte entry to a
  log; when the 1022-entry log of an 8 KB page is full, the contents move to the next of the three
  pages, which erases that page. So each sector is erased once per 3066 changed bytes, and the
  flash endurance in erase cycles (see the AT32F403A datasheet) times 3066 is the number of byte
  changes the EEPROM takes in total, wherever they fall.
- **Timing** (measured): a write that only adds a log entry takes about 30 us at 240 MHz and 90 us at
  72 MHz; the write that moves to a new page takes up to about 130 ms (about 25 ms per 2 KB sector
  erased). Interrupts keep running meanwhile: `millis()` keeps counting and USB Serial stays
  connected (tested with continuous echo traffic through about 20 page moves at each speed). Sketches over 512 KB, whose code then reaches
  bank 2, pause during an erase. Do not use EEPROM from an interrupt handler.
- **RAM**: 4.5 KB (a copy of the contents, read from flash at first use, and a change map).

**Examples**: **File** -> **Examples** -> **EEPROM** -> `eeprom_read`, `eeprom_write`, `eeprom_put_get`,
`eeprom_clear`.

On the AT32F405 board `#include <EEPROM.h>` stops the build with "EEPROM is not supported on the
AT32F405 board yet".

## AT32F405 board

**Preview in 0.3.0: it compiles, but nothing has been tested on hardware yet** (the board had not
arrived when 0.2.0, 0.2.1 and 0.3.0 were released). Expect fixes in a later release. The board
**AT32F405CCT7 CoreBoard (WeAct)** is the WeAct AT32F405 48-pin core board: AT32F405CCT7, 216 MHz,
12 MHz crystal, 256 KB flash, 96 KB of its 102 KB RAM used (the 96 KB that stays when SRAM parity
check is on). In the table, "yes" means it is written and compiles; none of it has run on a board.
Untested so far: the clock setup at every speed, the pins, `Serial` and `Serial2`, `Wire`, and both
upload methods. What it can do so far:

| Feature | AT32F405 board |
| --- | --- |
| Clock, CPU speed menu | yes: 216 MHz (default), 192, 144, 120, 108 or 72 MHz |
| `millis()`, `micros()`, `delay()`, `delayMicroseconds()` | yes (SysTick, as on the F403A) |
| `pinMode()`, `digitalWrite()`, `digitalRead()`, `shiftOut()`, `shiftIn()`, `pulseIn()` | yes |
| `Serial` | USART1: TX PA9, RX PA10 |
| `Serial2` | USART2: TX PA2, RX PA3 |
| `Wire` | the core's software I2C (PB6 SCL, PB7 SDA), as before (hardware I2C not yet); compiles, untested. `SoftWire` (any two pins) too |
| `analogRead()`, `analogWrite()` / PWM, `attachInterrupt()`, `tone()` | not yet: calling one stops the build with "... is not supported on the AT32F405 board yet" |
| `SPI`, `SoftwareSerial` | not yet: including the header stops the build with the same message |
| USB (Serial over USB) | not yet. The board's USB-C goes to the F405's high-speed OTG port (OTGHS1), not to PA11/PA12 |

Board pins (schematic `WeAct-AT32F405CxTx_Coreboard_V10`): LED on **PC13**, lit when LOW
(`LED_BUILTIN`); the KEY button is on **PF11** (the BOOT0 pin), HIGH while pressed (`USER_BTN`).
PC13 to PC15 can only sink a little current (datasheet note 4), which is how the LED is wired.

**CPU speed**: the 12 MHz crystal feeds the PLL with pre-divider 1; speed = 12 MHz x NS / FP and
the USB clock 12 MHz x NS / FU = 48 MHz at every speed (values in `boards.txt`, checked at compile
time in `cores/arduino/libcore/at32f402_405_clock.c`). AHB and APB2 run at the CPU clock, APB1 at
half (at most 120 MHz). Flash wait states are one per 32 MHz, and the LDO is raised to 1.3 V above
192 MHz (reference manual 3.5 and 5.8.1, datasheet table 15).

**Upload**: two methods under **Tools** -> **Upload method**.

- **AT32 pyOCD (ST-Link/DAPLink)** (default), through `tools/pyocd_upload_f405.sh`.
  It needs Artery's AT32F402_405 device pack, which `tools/pyocd_setup.sh` installs (see "AT32 pyOCD"
  above). The upload script takes the newest such pack and looks up the AT32F405CCT7 target in it.
- **AT32 dfu-util (DFU bootloader)**, over the board's USB-C port with no debug probe. It uses the
  same `tools/dfu_upload.sh` as the F403A (see "AT32 dfu-util" above): the F405's ROM bootloader
  has the same USB ID, `2e3c:df11`, and the flash starts at the same 0x08000000. The USB-C port is
  wired to the F405's high-speed OTG pins (OTGHS1), which the bootloader serves because the board
  has a 12 MHz crystal (datasheet table 5). The **KEY** button is wired to **BOOT0**, so to enter
  DFU mode: plug in the USB-C port, hold **KEY**, tap **RESET**, release **KEY**. `dfu-util -l`
  should then list `[2e3c:df11]`; if it does not, the upload stops with that message.
  **Not yet tested on hardware**: the USB ID comes from a public F405 project
  (github.com/koendv/at32f405-uf2boot) that flashes the chip with the same `dfu-util` command.

**First check on the board**: **File** -> **Examples** -> **01.Basics** -> **ClockCheck405** prints
the clocks, PLL, LDO and flash settings over `Serial` (USART1, 115200 baud), counts CPU cycles
against `millis()`, and blinks the LED. **HelloSerial** works on both boards.

**How the core holds two chip families**: the F405 board's `build.extra_flags` defines
`AT32F402_405_SERIES`; files in `cores/arduino` that are AT32F403A-only are wrapped in
`#ifndef AT32F402_405_SERIES`, and the few shared files pick the right headers with `#ifdef`. The
F405 board sets its own include paths (`compiler.FrameLib.c.flags`) to Artery's AT32F402/405
library in `system/AT32F402_405`, and its variant `variants/AT32F405CCT7` holds the startup
file, linker script, pin map and `FrameLib.a`. Rebuild that archive after changing the library
with `sh system/AT32F402_405/build_framelib.sh`. The AT32F403A build is unchanged.

## Development install (macOS)

To work on this core from a clone, link the clone into the sketchbook instead of installing it
through the Boards Manager:

```bash
mkdir -p ~/Documents/Arduino/hardware/KenjutsuGH
ln -s "$PWD" ~/Documents/Arduino/hardware/KenjutsuGH/at32
```

Run it from the clone's root folder. The sketchbook folder is `directories.user` in
`~/.arduinoIDE/arduino-cli.yaml`. Then **Tools** -> **Reload Board Data** in the IDE.
The compiler comes from any installed `xpack-arm-none-eabi-gcc` tool, for example the one the
STM32 core installs; arduino-cli resolves it without the WeActStudio package.

Compile from the command line with the speed and USB setting in the board name (`usb=CDC` or
`usb=none`):

```bash
arduino-cli compile -b KenjutsuGH:at32:WeActStudioAT32F4:cpu_speed=240mhz,usb=CDC libraries/Generic_Examples/examples/01.Basics/ClockCheck
```

To undo the development install, remove the link (this removes the link only, not the clone):

```bash
rm ~/Documents/Arduino/hardware/KenjutsuGH/at32
rmdir ~/Documents/Arduino/hardware/KenjutsuGH
```

**The link hides the Boards Manager release.** While the link exists, the IDE and arduino-cli
use the development core and hide the Boards Manager release of KenjutsuGH:at32, because both
have the same `packager:arch`: the Boards Manager does not list it, and
`arduino-cli core search` or `core install KenjutsuGH:at32` reports it as not found. To test or
install the release, remove the link with the commands above and choose **Tools** ->
**Reload Board Data**. Afterwards, put the link back with the commands at the top of this section
and reload the board data again.

A development install made before the rename sits at `hardware/WeActStudio/at32f403a`; remove that
link the same way, or the IDE lists the boards twice.

## Disclaimer

The code and information provided in this repository are for educational and informational purposes only. While efforts have been made to ensure the accuracy and reliability of the content, no warranty, express or implied, is provided regarding the completeness, accuracy, reliability, suitability, or availability of the code or information contained herein.

Usage of the code and information from this repository is at your own risk. The author(s) and contributors of this repository shall not be liable for any loss, damage, or injury arising from the use of or reliance on the code or information provided, including but not limited to direct, indirect, incidental, consequential, or punitive damages.

Furthermore, the code and information provided in this repository may be subject to change without notice. The author(s) and contributors reserve the right to modify, update, or remove any content from this repository at their discretion.

By accessing and using the code and information from this repository, you agree to indemnify and hold harmless the author(s) and contributors from any claims, damages, losses, liabilities, costs, and expenses arising from or related to your use of or reliance on the code or information provided herein.
