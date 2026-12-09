# ArduinoCore-AT32F4
## Introduction

This repository is a fork of the original work by [WeActStudio](https://github.com/WeActStudio/ArduinoCore-AT32F4).

The purpose of this fork is to extend support for compiling and uploading Arduino code to WeAct AT32F4-based boards. It's important to note that this fork does not aim to introduce improvements or fixes to the original work by WeActStudio.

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
other methods work straight after the install. For pyOCD you need both of these:

1. `pyocd` 0.46.1 (`python3 -m venv "$HOME/Library/Application Support/AT32_STM32duino/pyocd-venv"`, then
   `pip install pyocd==0.46.1` in it), or any `pyocd` on your `PATH`.
2. Artery's AT32F403A_407 CMSIS pack, version 2.0.9 (`ArteryTek.AT32F403A_407_DFP.2.0.9.pack`, in Artery's
   Keil add-on), copied with its SRAM size set to 96 KB (its `IRAM1` line says `0x38000`, the chip has
   `0x18000` out of reset) as
   `~/Library/Application Support/AT32_STM32duino/packs/ArteryTek.AT32F403A_407_DFP.2.0.9.ram96.pack`.
   Without that edit the first flash write faults.

`AT32_STM32duino/install.sh` and its `pyocd/make_pack.py` (the author's STM32duino helper repo, not part of
this package) do both steps. Without them `tools/pyocd_upload.sh` stops with "Run AT32_STM32duino/install.sh
first." and uploads nothing.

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

2. Proceed to **Tools** -> **Boards Manager** in the Arduino IDE and search for **AT32**.

<img src="images/BoardsManagerAT32.png" alt="Boards Manager" width="70%" height="70%">

3. After the installation is complete, you'll be able to select the WeActStudio board.

<img src="images/BoardSelected.png" alt="Select Board" width="70%" height="70%">

## Uploading to the WeActStudio board

For the purpose of this demonstration, navigate to **Files** -> **Examples** -> **01.Basics** -> **Blink**. Under the **Tools** menu, the following upload methods are available:

<img src="images/UploadMethods.png" alt="Select Board" width="70%" height="70%">

- The default option, **AT32 pyOCD (ST-Link/DAPLink)**, flashes over SWD with [pyOCD](https://pyocd.io), so it needs an ST-Link or DAPLink adapter. See "AT32 pyOCD" below for the one-time setup.
- **AT32 dfu-util (DFU bootloader)** flashes through the chip's USB DFU bootloader. See "AT32 dfu-util" below.
- **Artery DFU ISP** is currently not supported on macOS and will produce the following error when attempting to upload to the board:

<img src="images/DFU.png" alt="Artery DFU ISP" width="70%" height="70%">

- The next option is **Artery OpenOCD DAPLink**. Ensure that the DAPLink adapter is correctly connected to the AT32F4 board before proceeding with the upload. Now the upload should proceed as expected:

<img src="images/OpenOCD.png" alt="Artery OpenOCD DAPLink" width="70%" height="70%">
 
- The next option is **Artery OpenOCD ST-Link**. Ensure that the ST-Link adapter is correctly connected to the AT32F4 board before proceeding with the upload. Now the upload should proceed as expected:

<img src="images/OpenOCD_STLink.png" alt="Artery OpenOCD DAPLink" width="70%" height="70%"> 


### AT32 pyOCD (ST-Link/DAPLink)

`tools/pyocd_upload.sh` flashes `<sketch>.hex` to the AT32F403ACGU7 (pyOCD target `_at32f403acgu7`).
It uses the pyOCD in `~/Library/Application Support/AT32_STM32duino/pyocd-venv` first, then `pyocd` on
your `PATH`, and the patched Artery pack in `~/Library/Application Support/AT32_STM32duino/packs`
(Artery lists 224 KB of SRAM, the chip has 96 KB, so the stock pack faults on the first write).

One-time setup: run `install.sh` from the [AT32_STM32duino](../AT32_STM32duino) repo. It creates the venv
and the patched pack. Without them the upload stops with "Run AT32_STM32duino/install.sh first.".
Set `AT32_PYOCD_HOME` to use another folder than the default.

Wiring (ST-Link or DAPLink to the board's SWD pins): SWDIO, SWCLK and GND. Connect the adapter's 3V3
**only when the board's USB-C is unplugged**; with USB plugged in, leave 3V3 off so two supplies do not meet.
No serial port is selected or needed. `arduino-cli upload -b WeActStudio:at32f403a:WeActStudioAT32F4:upload_method=AT32pyOCD ...`
works too (tested with arduino-cli 1.6.0).

### AT32 dfu-util (DFU bootloader)

`tools/dfu_upload.sh` flashes `<sketch>.bin` to 0x08000000 with `dfu-util` (device `2e3c:df11`) and then
leaves DFU mode so the sketch starts. It uses `dfu-util` from your `PATH` (`brew install dfu-util`), or
the copy in the STM32 boards package (`~/Library/Arduino15/packages/STMicroelectronics/tools/STM32Tools/<version>/macosx/dfu-util`).

Enter DFU mode before uploading:

1. Plug the board's own USB-C port into the computer (data cable; adapter 3V3 unplugged).
2. Hold **BOOT0**.
3. Tap **NRST**.
4. Release **BOOT0**.

`dfu-util -l` should now list `[2e3c:df11]`. If it does not, the script says so and uploads nothing.
`dfu-util` may print `dfuERROR ... firmware is corrupt` while it clears the bootloader's state; it
recovers and the download continues. Only the flash at 0x08000000 is written, never the option bytes.

## CPU speed menu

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

`millis()`, the USARTs, `Wire` (I2C), the timers and `tone()` already read the clocks from
the chip and needed no change.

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
The IDE and `arduino-cli board list` recognise these IDs and name the port "AT32F403ACGU7 BlackPill Boards".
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

## Development install (macOS)

To work on this core from a clone, link the clone into the sketchbook instead of installing it
through the Boards Manager:

```bash
mkdir -p ~/Documents/Arduino/hardware/WeActStudio
ln -s "$PWD" ~/Documents/Arduino/hardware/WeActStudio/at32f403a
```

Run it from the clone's root folder. The sketchbook folder is `directories.user` in
`~/.arduinoIDE/arduino-cli.yaml`. Then **Tools** -> **Reload Board Data** in the IDE.
The compiler comes from any installed `xpack-arm-none-eabi-gcc` tool, for example the one the
STM32 core installs; arduino-cli resolves it without the WeActStudio package.

Compile from the command line with the speed and USB setting in the board name (`usb=CDC` or
`usb=none`):

```bash
arduino-cli compile -b WeActStudio:at32f403a:WeActStudioAT32F4:cpu_speed=240mhz,usb=CDC libraries/Generic_Examples/examples/01.Basics/ClockCheck
```

To undo the development install, remove the link (this removes the link only, not the clone):

```bash
rm ~/Documents/Arduino/hardware/WeActStudio/at32f403a
rmdir ~/Documents/Arduino/hardware/WeActStudio
```

## Disclaimer

The code and information provided in this repository are for educational and informational purposes only. While efforts have been made to ensure the accuracy and reliability of the content, no warranty, express or implied, is provided regarding the completeness, accuracy, reliability, suitability, or availability of the code or information contained herein.

Usage of the code and information from this repository is at your own risk. The author(s) and contributors of this repository shall not be liable for any loss, damage, or injury arising from the use of or reliance on the code or information provided, including but not limited to direct, indirect, incidental, consequential, or punitive damages.

Furthermore, the code and information provided in this repository may be subject to change without notice. The author(s) and contributors reserve the right to modify, update, or remove any content from this repository at their discretion.

By accessing and using the code and information from this repository, you agree to indemnify and hold harmless the author(s) and contributors from any claims, damages, losses, liabilities, costs, and expenses arising from or related to your use of or reliance on the code or information provided herein.
