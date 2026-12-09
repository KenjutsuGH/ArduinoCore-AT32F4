/*
 * USBSerial: Serial over the AT32F403A's USB device port (USB CDC ACM).
 *
 * ArduinoCore-AT32F4 (KenjutsuGH fork), T003. MIT licence, as the rest of this core.
 * Built on Artery's USB device stack and CDC class (cores/arduino/usb, Artery licence).
 *
 * Active when the board's Tools > USB menu is "CDC (Serial over USB)", which defines
 * USBCON. Then Serial is this port and Serial1 is USART1 (PA9/PA10).
 */
#ifndef __USBSerial_h
#define __USBSerial_h

#ifdef USBCON

#include "Arduino.h"
#include "Stream.h"

/* Bytes held between the host and the sketch. Powers of two. */
#ifndef USB_SERIAL_RX_BUFFER_SIZE
#  define USB_SERIAL_RX_BUFFER_SIZE   256
#endif
#ifndef USB_SERIAL_TX_BUFFER_SIZE
#  define USB_SERIAL_TX_BUFFER_SIZE   512
#endif
/* How long write() waits for room when the host is not reading (ms) */
#ifndef USB_SERIAL_WRITE_TIMEOUT
#  define USB_SERIAL_WRITE_TIMEOUT    100
#endif
#ifndef USB_SERIAL_PREEMPTIONPRIORITY
#  define USB_SERIAL_PREEMPTIONPRIORITY  1
#endif
#ifndef USB_SERIAL_SUBPRIORITY
#  define USB_SERIAL_SUBPRIORITY         0
#endif

class USBSerial : public Stream
{
public:
    /* USB starts before setup(); begin() is here for sketches written for a UART */
    void begin(uint32_t baudRate = 0) { (void)baudRate; }
    template <typename Config>
    void begin(uint32_t baudRate, Config config) { (void)baudRate; (void)config; }
    void end(void) {}

    virtual int available(void);
    virtual int peek(void);
    virtual int read(void);
    virtual int availableForWrite(void);
    /* Waits until the host has taken everything written (or the write timeout passes) */
    virtual void flush(void);

    virtual size_t write(uint8_t c);
    virtual size_t write(const uint8_t *buffer, size_t size);
    inline size_t write(unsigned long n) { return write((uint8_t)n); }
    inline size_t write(long n) { return write((uint8_t)n); }
    inline size_t write(unsigned int n) { return write((uint8_t)n); }
    inline size_t write(int n) { return write((uint8_t)n); }
    using Print::write;

    /* True when the host has configured the device and a program has the port open (DTR) */
    operator bool(void);

    uint32_t baud(void);   /* the baud rate the host program set (no effect on USB speed) */
    bool dtr(void);
    bool rts(void);
};

extern USBSerial Serial;

#endif /* USBCON */

#endif
