# T001 CLOCK_FIX: report

| Field | Value |
| --- | --- |
| Result | DONE |
| Branch | t001-clock-fix |
| Commits | see `git log --oneline --grep T001` |
| Pushed / merged | merged to main (`T001: merge t001-clock-fix`) and pushed with the task branch (header said ask; Pieter said yes) |
| Build | 12 of 12 compiles OK (Blink and ClockCheck at 240/216/192/144/120/72); 0 warnings from touched files. Each build has the same 2 linker warnings as the untouched baseline (newlib `_link`, RWX LOAD segment) |
| Tests | no test suite; hardware: ClockCheck at 240 and 72 MHz checked over SWD, all values as expected |
| Model used | opus (Opus 5.5), effort as launched |
| Installs | none (arduino-cli takes the STM32 package's xpack-arm-none-eabi-gcc 13.2.1-1.1) |

## What was done
- Dev install: `~/Documents/Arduino/hardware/WeActStudio/at32f403a` links to this repo (sketchbook from `arduino-cli.yaml`). Baseline Blink: 5340 bytes flash, 572 RAM. Undo steps in README.
- `boards.txt`: the three PLL menus are now one "CPU speed" menu, 240 (default) / 216 / 192 / 144 / 120 / 72 MHz, each setting `build.f_cpu`, `F_PLL_MULT` (speed / 8) and the range; HEXT direct (`F_PLL_CLOCK_SOURCE=1`). `platform.txt` unchanged.
- Clock file: HICK divider moved to `#elif F_PLL_CLOCK_SOURCE == 0`; Artery's order and auto step kept. Datasheet DS V2.01: fPCLK1 and fPCLK2 max 120 MHz, so /2 at 240 is at the limit, within spec. fADC max 28 MHz; APB2/8 gives 15 MHz at 240.
- Timing: `micros()`/`delay_us()` use cycles per us and SysTick load cached at `Delay_Init()` from `system_core_clock`; `pulseIn` uses `system_core_clock`; SPI1 from APB2, SPI2/3 from APB1 via `crm_clocks_freq_get()`; PWM limit uses `Timer_GetClockMax()`.
- New `libraries/Generic_Examples/examples/01.Basics/ClockCheck` (Serial = USART1, TX PA9, RX PA10). README: CPU speed menu, what changed, dev install.

Sizes (all speeds equal): Blink 5364 flash / 580 RAM; ClockCheck 9164 / 1864.

Hardware (pyOCD venv, ram96 pack, `_at32f403acgu7`, values read over SWD):

| | 240 MHz | 72 MHz |
| --- | --- | --- |
| system_core_clock | 240000000 | 72000000 |
| CRM cfg | PLL, HEXT x30 no div, >72, APB1/2 /2 | PLL, HEXT x9 no div, <=72, APB1/2 /2 |
| DWT cycles per second (sketch) | 239999999 | 71999999 |
| CYCCNT against millis (host reads) | 239.99 MHz | 71.98 MHz |
| micros - millis over 5 s | 0 us | 0 us |
| delayMicroseconds(10000) by micros | 10000 us | 10002 us |
| busy loop, 2M passes | 66675 us | 222310 us (3.33x) |

Other clock users checked: USART (`usart_init`) and I2C (`i2c_init`) read `crm_clocks_freq_get()` in the driver, OK. `Wire` is bit-banged on `delayMicroseconds`, now right. `millis()`, timers and `tone()` use real clocks. `Arduino.h` `clockCyclesPerMicrosecond()` etc. and `CYCLES_PER_MICROSECOND` still use `F_CPU`, which now matches the menu. `Timer_GetClockMax()` returns APB1 x2 for every timer, including the APB2 timers (TMR1/8/9/10/11): right only while APB1 and APB2 have equal dividers (they do).

## Deviations from the task
- `micros()` now reads the tick count and SysTick value as a pair (re-reads if the interrupt ran between them). Before, it could jump back 1 ms; ClockCheck's check depends on it.
- ClockCheck also keeps its results in `clockCheck*` globals for reading over SWD, adds a `delayMicroseconds(10000)` line, and re-enables the DWT cycle counter before each measurement: after `pyocd flash` detached, the first run read 0 cycles (the detach switched trace off).
- STATUS went to IN PROGRESS late (after the edits, not at branch creation).

## Failed commands
None.

## Questions for Chat
None.

## For Pieter to check by hand
- Arduino IDE: Tools > Reload Board Data, pick the AT32F403ACGU7 board, check Tools > CPU speed shows the six speeds (arduino-cli `board details` already lists them).
- With a USB-serial adapter on PA9/PA10, the ClockCheck printout (not read here; this core has no USB CDC). The board now holds ClockCheck at 72 MHz.

## Suggested next task
`SPIClass::setClock` rounds the divider down, so a ratio that is not a power of two (e.g. 120 MHz / 4 MHz) picks a faster SPI clock than asked (7.5 MHz); round up instead.
