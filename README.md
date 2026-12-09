# ArduinoCore-AT32F4
## Introduction

This repository is a fork of the original work by [WeActStudio](https://github.com/WeActStudio/ArduinoCore-AT32F4).

The purpose of this fork is to extend support for compiling and uploading Arduino code to WeAct AT32F4-based boards. It's important to note that this fork does not aim to introduce improvements or fixes to the original work by WeActStudio.

### Changes for macOS M1

This fork includes the following changes specifically for macOS M1:

- Addition of the ARM64 version of the GCC compiler (`xpack-arm-none-eabi-gcc-11.2.1-1.2-darwin-arm64`).
- Inclusion of the Artery OpenOCD port, which provides versions for Windows, Linux, and macOS.
- Addition of a shell script for the Artery ISP Console upload method. This script prints a message indicating that this upload method is currently not available for macOS.

### Supported Upload Methods

Currently, the following upload method is supported:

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

- The default option, **Artery DFU ISP**, is currently not supported on macOS and will produce the following error when attempting to upload to the board:

<img src="images/DFU.png" alt="Artery DFU ISP" width="70%" height="70%">

- The next option is **Artery OpenOCD DAPLink**. Ensure that the DAPLink adapter is correctly connected to the AT32F4 board before proceeding with the upload. Now the upload should proceed as expected:

<img src="images/OpenOCD.png" alt="Artery OpenOCD DAPLink" width="70%" height="70%">
 
- The next option is **Artery OpenOCD ST-Link**. Ensure that the ST-Link adapter is correctly connected to the AT32F4 board before proceeding with the upload. Now the upload should proceed as expected:

<img src="images/OpenOCD_STLink.png" alt="Artery OpenOCD DAPLink" width="70%" height="70%"> 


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
- The PWM frequency limit uses the timer clock instead of `F_CPU`.
- The HICK divider in `at32f403a_407_clock.c` is now set when the PLL source is HICK (it was
  set for HEXT by mistake). The menu always uses HEXT.

`millis()`, `Serial` (USART), `Wire` (I2C), the timers and `tone()` already read the clocks from
the chip and needed no change.

To check a board, open **File** -> **Examples** -> **01.Basics** -> **ClockCheck**. It prints the
clocks over `Serial` (USART1: TX on PA9, RX on PA10, 115200 baud, through a USB-serial adapter),
compares `micros()` with `millis()` over 5 s, times a busy loop and blinks PC13.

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

Compile from the command line with the speed in the board name:

```bash
arduino-cli compile -b WeActStudio:at32f403a:WeActStudioAT32F4:cpu_speed=240mhz libraries/Generic_Examples/examples/01.Basics/ClockCheck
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
