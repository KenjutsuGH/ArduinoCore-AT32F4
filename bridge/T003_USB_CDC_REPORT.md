# T003 USB_CDC: report

| Field | Value |
| --- | --- |
| Result | DONE |
| Branch | t003-usb-cdc |
| Commits | see `git log --oneline --grep T003` |
| Pushed / merged | pushed and merged to main (`T003: merge t003-usb-cdc`); header said ask, Pieter said yes to both |
| Build | 24 of 24 clean compiles OK (Blink and ClockCheck, six speeds, USB CDC and None); 0 compiler warnings; same 2 linker warnings as before (newlib `_link`, RWX LOAD segment). Sizes: Blink 12136 / 2544 (CDC), 5364 / 580 (None, same as baseline); ClockCheck 14420 / 2580 (CDC), 9216 / 1864 (None) |
| Tests | no test suite; hardware checks below (final code) |
| Model used | opus (Opus 5.5), effort as launched |
| Installs | none |

## What was done
- `boards.txt` menu "USB": "CDC (Serial over USB)" (default, `-DUSBCON -DUSBD_USE_CDC`) and "None (Serial = USART1 PA9/PA10)"; `platform.txt` passes `{build.usb_flags}` to the C and C++ recipes.
- `cores/arduino/usb/`: Artery's `usbd_drivers` (7 files, byte-identical to SDK V2.0.9), the CDC class (DTR/RTS kept, product string "AT32F403A BlackPill", VID/PID Artery's 2E3C:5740 as Pieter chose) and `usb_conf.h` from the vcp_loopback example. Artery headers kept; every change marked "T003". The USB peripheral driver was already in `FrameLib.a`.
- `USBSerial` (`cores/arduino/USBSerial.h/.cpp`): 256-byte rx ring (OUT endpoint held off with NAK when full, so no bytes lost), 512-byte tx ring, zero-length packet after a full one, `operator bool` = configured and DTR, `flush()` waits for the host, `write()` waits 100 ms once then drops while nobody reads. USB IRQ remapped to `USBFS_MAPL_IRQn` (not shared with CAN1). Started from `Core_Init()` before `setup()`.
- USB clock: PLL /4, /3, /2.5, /1.5 at 192, 144, 120, 72 MHz; HICK 48 MHz with ACC trim at 216 and 240 MHz (Artery's `usb_clock48m_select`).
- With CDC, `Serial` = USB and `Serial1` = USART1. ClockCheck waits up to 10 s for the port, prints which Serial it uses. README: new "USB menu" section.

## Hardware results (ST-Link SWD, USB-C to the Mac)
- Port `/dev/cu.usbmodem48020AFF19611` appears, macOS AppleUSBACMData attached, 2E3C:5740 "Artery" / "AT32F403A BlackPill".
- ClockCheck over USB at 240, 192 and 72 MHz: all values as in T001 (cycles/s 239.999 / 191.999 / 71.999 MHz, micros - millis 0 us). Port opened 20 s late at 240: first 512 bytes delivered, later lines dropped, sketch kept running.
- 1 MB echo (random data, host writes and reads together), final code: 2 of 2 identical at each of 240, 216, 192, 144, 120 and 72 MHz, plus 5 of 5 at 72 before the last full run. 576 kB/s each way at 192 MHz and above, 508 at 144, 457 at 120, 327 at 72.
- USB = None at 240: no USB code linked, no USB device on the bus; ClockCheck over SWD: 239999996 cycles/s, micros - millis 0, delay 10000 us, busy loop 66675 us (identical to T001).

## Deviations from the task
- Two bugs found by the 72 MHz echo test and fixed: (1) Artery's `USB_CLEAR_TXTC` / `USB_CLEAR_RXTC` can clear the other endpoint completion flag if the hardware sets it mid-write, stalling the port; `usb_conf.h` redefines them race-free (as ST's HAL does). (2) My own `read()` could hand a ring slot back before reading it (compiler reordering); fixed with `__DMB()`.
- USB = None also gets `Serial1` as a reference to `Serial` (USART1), so sketches using `Serial1` build both ways. Cost 4 bytes of flash; behaviour unchanged.
- Test tools (echo sketch, Python host script) stayed in the session scratchpad, not in the repo.

## Failed commands
- `unzip` of the whole SDK zip into the scratchpad: `write error (disk full?)` on a PDF with a non-ASCII name. Cause: the file name, not disk space. Fix: extracted only the needed paths (`unzip -q <zip> 'middlewares/usbd_drivers/*' ...`).

## Questions for Chat
None.

## For Pieter to check by hand
- Arduino IDE: Tools > Reload Board Data; Tools > USB lists CDC first; Serial Monitor on the usbmodem port shows ClockCheck.
- The board now runs ClockCheck at 240 MHz with CDC.

## Suggested next task
Add `vid.0=0x2E3C` / `pid.0=0x5740` to boards.txt so the IDE names the board on its port.
