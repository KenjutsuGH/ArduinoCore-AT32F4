# T003 USB_CDC

| Field | Value |
| --- | --- |
| Repo | /Users/pkruger/Documents/Tools/WeAct_Studio_AT32F403A_BlackPill/KenjutsuGH_ArduinoCore-AT32F4 |
| Refs | T002 |
| Model | opus, high effort |
| Branch | t003-usb-cdc |
| Skills | cc-bridge |
| Commit | yes |
| Push | ask |
| Merge to main | ask |
| Release | no |

## Goal
`Serial` over the BlackPill's USB-C port (USB CDC) in this core, as STM32duino offers, so no
USB-serial adapter is needed. Selected from a Tools menu, default on.

## Background
- Artery's USB device stack and CDC class ship in the firmware library in
  `../WeActStudio_WeActStudio.BlackPill/SDK/AT32F403A_407_Firmware_Library_V2.0.9.zip`
  (`middlewares/usb_drivers`, `middlewares/usbd_class/cdc`, and the `usb_device/vcp_loopback` example).
  WeAct's MSC example in the same repo shows their USB clock setup.
- USB needs 48 MHz. The PLL USB divider goes to /4 at most (/1.5, /2, /2.5, /3, /3.5, /4):
  192 /4, 144 /3, 120 /2.5, 72 /1.5 work from the PLL; 240 and 216 must use HICK 48 MHz with the ACC
  trim against USB SOF (AT32_STM32duino's variant does this; verified on hardware at 240).
- Licence: keep Artery's file headers.

## Do
1. Menu "USB": "CDC (Serial over USB)" default, "None (Serial = USART1 PA9/PA10)". With CDC on,
   `Serial` is the USB port and `Serial1` stays USART1.
2. Bring in only the Artery USB files needed for CDC. Choose the USB clock per CPU speed as above.
3. Implement a `USBSerial` (Stream) class: begin/available/read/write/flush, `operator bool` for DTR,
   non-blocking write with a timeout when no host is reading.
4. VID/PID: use Artery's VCP example IDs unless Pieter gives others; ask before choosing.
5. Update ClockCheck to print over the selected Serial. README.

## Tests and checks
- Compile at all six speeds with USB on and off. On hardware: CDC port appears on the Mac at 240, 192
  and 72, ClockCheck prints, and a 1 MB echo test through the port has no lost bytes.

## Do not
- No AT32F405 work. No release.

## Done when
- The CDC port works at 240 and 192 on hardware, and USB off builds behave as before.
