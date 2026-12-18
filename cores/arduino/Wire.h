/******************************************************************************
 * The MIT License
 *
 * Copyright (c) 2010 LeafLabs LLC.
 *
 * Permission is hereby granted, free of charge, to any person
 * obtaining a copy of this software and associated documentation
 * files (the "Software"), to deal in the Software without
 * restriction, including without limitation the rights to use, copy,
 * modify, merge, publish, distribute, sublicense, and/or sell copies
 * of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be
 * included in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
 * NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS
 * BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
 * ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *****************************************************************************/

/*
 * T015: Wire.
 *
 * AT32F403A: Wire is hardware I2C1 on PB6 (SCL) / PB7 (SDA) and Wire2 is
 * hardware I2C2 on PB10 (SCL) / PB11 (SDA). Master only, polled, 100 kHz or
 * 400 kHz, with the standard Arduino Wire API. Every wait has a timeout, so a
 * stuck or missing bus returns an error instead of hanging.
 *
 * AT32F405 board: Wire is still the software (bit-bang) master on PB6/PB7,
 * unchanged; the hardware version is not written for that chip yet.
 *
 * The bit-bang master is also available on both boards as SoftWire (any two
 * pins): #include <SoftWire.h>.
 */

#ifndef _WIRE_H_
#define _WIRE_H_

#if defined(AT32F402_405_SERIES)

#include "SoftWire.h"

/* F405 board: Wire is the software master, as before T015 */
class TwoWire : public SoftWire
{
public:
    TwoWire(uint8_t scl, uint8_t sda, uint8_t delay) : SoftWire(scl, sda, delay) {}
};

extern TwoWire Wire;

#else /* AT32F403A */

#include "Arduino.h"
#include "Stream.h"

#ifndef BUFFER_LENGTH
#  define BUFFER_LENGTH WIRE_BUFF_SIZE
#endif

/* Libraries test this to know that end() exists */
#define WIRE_HAS_END 1

class TwoWire : public Stream
{
public:
    TwoWire(i2c_type *i2c, uint8_t scl, uint8_t sda);

    /* Join the bus as master. Frees a bus whose SDA is held low (9 SCL pulses). */
    void begin(void);
    /* Release the pins and switch the I2C block off */
    void end(void);
    /* 100000 or 400000 Hz. Anything else goes to the nearer of the two:
       up to 250000 gives 100 kHz, above that 400 kHz. */
    void setClock(uint32_t frequency);
    uint32_t getClock(void) const { return clockHz; }

    void beginTransmission(uint8_t address);
    void beginTransmission(int address) { beginTransmission((uint8_t)address); }
    /* 0 ok, 1 data too long for the buffer (nothing sent), 2 NACK on address,
       3 NACK on data, 4 other error (bus error, arbitration lost, not begun),
       5 timeout. With sendStop false the bus is kept for a repeated start. */
    uint8_t endTransmission(uint8_t sendStop);
    uint8_t endTransmission(void) { return endTransmission((uint8_t)true); }

    /* Returns the number of bytes read (0 on any error). Always ends with a
       STOP: sendStop is accepted for compatibility but a read is never left
       open for a repeated start. */
    uint8_t requestFrom(uint8_t address, uint8_t quantity, uint32_t iaddress, uint8_t isize, uint8_t sendStop);
    uint8_t requestFrom(uint8_t address, uint8_t quantity, uint8_t sendStop);
    uint8_t requestFrom(uint8_t address, uint8_t quantity);
    uint8_t requestFrom(int address, int quantity);
    uint8_t requestFrom(int address, int quantity, int sendStop);

    virtual size_t write(uint8_t data);
    virtual size_t write(const uint8_t *data, size_t quantity);
    virtual int available(void);
    virtual int read(void);
    virtual int peek(void);
    virtual void flush(void);

    inline size_t write(unsigned long n) { return write((uint8_t)n); }
    inline size_t write(long n) { return write((uint8_t)n); }
    inline size_t write(unsigned int n) { return write((uint8_t)n); }
    inline size_t write(int n) { return write((uint8_t)n); }
    using Print::write;

private:
    i2c_type *i2c;
    uint8_t sclPin;
    uint8_t sdaPin;
    uint32_t clockHz;
    bool begun;
    bool busHeld;          /* last write ended without STOP */

    uint8_t txAddress;
    uint8_t txBuffer[BUFFER_LENGTH];
    uint8_t txLength;
    bool txOverflow;
    bool transmitting;

    uint8_t rxBuffer[BUFFER_LENGTH];
    uint8_t rxIndex;
    uint8_t rxLength;

    void enableClock(bool on);
    void recoverBus(void);
    void configure(void);
    void reinit(void);
    uint8_t waitFlag(uint32_t flag, bool checkAck);
    uint8_t waitStopSent(void);
    uint8_t start(uint8_t address, bool read);
    uint8_t fail(uint8_t code);
    uint8_t masterWrite(uint8_t address, const uint8_t *data, uint8_t length, bool sendStop);
    uint8_t masterRead(uint8_t address, uint8_t *data, uint8_t length);
};

extern TwoWire Wire;
extern TwoWire Wire2;

#endif /* AT32F402_405_SERIES */

#endif // _WIRE_H_
