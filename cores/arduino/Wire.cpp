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
 * AT32F403A: hardware I2C master (polled), see Wire.h. The transfer sequences
 * follow the AT32F403A/407 reference manual (11.4.2, master transmitter and
 * master receiver) and Artery's i2c_application.c (firmware library V2.0.9).
 * Bus clocks come from the chip: i2c_init() reads APB1 with crm_clocks_freq_get().
 *
 * AT32F405 board: Wire is the software master (SoftWire.cpp), as before.
 */

#include "Wire.h"

#if defined(AT32F402_405_SERIES)

TwoWire Wire(WIRE_SCL_PIN, WIRE_SDA_PIN, WIRE_DELAY);

#else /* AT32F403A */

#ifndef WIRE_TIMEOUT_MS
#  define WIRE_TIMEOUT_MS 25
#endif

/* endTransmission() results */
#define WIRE_OK             0
#define WIRE_DATA_TOO_LONG  1
#define WIRE_NACK_ADDR      2
#define WIRE_NACK_DATA      3
#define WIRE_OTHER          4
#define WIRE_TIMEOUT        5
/* internal: ACKFAIL seen while waiting (mapped to 2 or 3 by the caller) */
#define WIRE_NACK           0x10

#define WIRE_CTRL1_GENSTOP  ((uint32_t)0x0200)

TwoWire::TwoWire(i2c_type *i2cx, uint8_t scl, uint8_t sda)
    : i2c(i2cx), sclPin(scl), sdaPin(sda), clockHz(100000), begun(false), busHeld(false),
      txAddress(0), txLength(0), txOverflow(false), transmitting(false),
      rxIndex(0), rxLength(0)
{
}

void TwoWire::enableClock(bool on)
{
    crm_periph_clock_type clock;
    if (i2c == I2C1)
    {
        clock = CRM_I2C1_PERIPH_CLOCK;
    }
    else if (i2c == I2C2)
    {
        clock = CRM_I2C2_PERIPH_CLOCK;
    }
    else
    {
        clock = CRM_I2C3_PERIPH_CLOCK;
    }
    crm_periph_clock_enable(clock, on ? TRUE : FALSE);
}

/* With the pins as open-drain GPIO: if a device holds SDA low (it was cut off
   in the middle of a byte), clock SCL up to 9 times until it lets go, then
   send a STOP. */
void TwoWire::recoverBus(void)
{
    pinMode(sclPin, INPUT);
    pinMode(sdaPin, INPUT);
    digitalWrite_HIGH(sclPin);  /* output latch high before the pins become outputs */
    digitalWrite_HIGH(sdaPin);
    pinMode(sclPin, OUTPUT_OPEN_DRAIN);
    pinMode(sdaPin, OUTPUT_OPEN_DRAIN);
    delayMicroseconds(10);

    if (digitalRead(sdaPin) == HIGH)
    {
        return;
    }

    for (uint8_t i = 0; i < 9 && digitalRead(sdaPin) == LOW; i++)
    {
        digitalWrite_LOW(sclPin);
        delayMicroseconds(5);
        digitalWrite_HIGH(sclPin);
        uint32_t t0 = micros();
        while (digitalRead(sclPin) == LOW && (micros() - t0) < 1000)
        {
            /* the device may stretch the clock */
        }
        delayMicroseconds(5);
    }

    /* STOP: SDA rises while SCL is high */
    digitalWrite_LOW(sclPin);
    delayMicroseconds(5);
    digitalWrite_LOW(sdaPin);
    delayMicroseconds(5);
    digitalWrite_HIGH(sclPin);
    delayMicroseconds(5);
    digitalWrite_HIGH(sdaPin);
    delayMicroseconds(5);
}

/* Reset the I2C block and set it up for clockHz. */
void TwoWire::configure(void)
{
    i2c_reset(i2c);
    i2c_init(i2c, I2C_FSMODE_DUTY_2_1, clockHz);
    i2c_own_address1_set(i2c, I2C_ADDRESS_MODE_7BIT, 0);
    i2c_master_receive_ack_set(i2c, I2C_MASTER_ACK_CURRENT);
    i2c_ack_enable(i2c, FALSE);
    i2c_enable(i2c, TRUE);
}

/* Free the bus, reset the block and give the pins back to it. Used by begin()
   and after a timeout, bus error or lost arbitration. */
void TwoWire::reinit(void)
{
    recoverBus();
    configure();
    pinMode(sclPin, OUTPUT_AF_OD);
    pinMode(sdaPin, OUTPUT_AF_OD);

    /* A glitch while the pins switch over can leave the busy flag set on an
       idle bus; a software reset of the block clears it. */
    delayMicroseconds(10);
    if (i2c_flag_get(i2c, I2C_BUSYF_FLAG) != RESET
        && digitalRead(sclPin) == HIGH && digitalRead(sdaPin) == HIGH)
    {
        i2c_software_reset(i2c, TRUE);
        i2c_software_reset(i2c, FALSE);
        configure();
    }
    busHeld = false;
}

void TwoWire::begin(void)
{
    rxIndex = 0;
    rxLength = 0;
    txLength = 0;
    txOverflow = false;
    transmitting = false;

    enableClock(true);
    reinit();
    begun = true;
}

void TwoWire::end(void)
{
    if (!begun)
    {
        return;
    }
    i2c_enable(i2c, FALSE);
    i2c_reset(i2c);
    enableClock(false);
    pinMode(sclPin, INPUT);
    pinMode(sdaPin, INPUT);
    begun = false;
    busHeld = false;
}

void TwoWire::setClock(uint32_t frequency)
{
    clockHz = (frequency > 250000) ? 400000 : 100000;
    if (begun)
    {
        /* i2c_init() turns the block off to change the clock */
        i2c_init(i2c, I2C_FSMODE_DUTY_2_1, clockHz);
        i2c_enable(i2c, TRUE);
    }
}

/* Wait until flag is set. Returns WIRE_OK, WIRE_NACK (ACKFAIL, only when
   checkAck), WIRE_OTHER (bus error, arbitration lost) or WIRE_TIMEOUT. */
uint8_t TwoWire::waitFlag(uint32_t flag, bool checkAck)
{
    uint32_t t0 = millis();
    while (i2c_flag_get(i2c, flag) == RESET)
    {
        uint32_t sts = i2c->sts1;
        if (checkAck && (sts & I2C_ACKFAIL_FLAG))
        {
            return WIRE_NACK;
        }
        if (sts & (I2C_ARLOST_FLAG | I2C_BUSERR_FLAG))
        {
            return WIRE_OTHER;
        }
        if ((millis() - t0) > WIRE_TIMEOUT_MS)
        {
            return WIRE_TIMEOUT;
        }
    }
    return WIRE_OK;
}

/* The STOP bit clears when the STOP has gone out; no START before that. */
uint8_t TwoWire::waitStopSent(void)
{
    uint32_t t0 = millis();
    while (i2c->ctrl1 & WIRE_CTRL1_GENSTOP)
    {
        if ((millis() - t0) > WIRE_TIMEOUT_MS)
        {
            return WIRE_TIMEOUT;
        }
    }
    return WIRE_OK;
}

/* Clean up after a failed transfer and pass the code on. */
uint8_t TwoWire::fail(uint8_t code)
{
    if (code == WIRE_NACK_ADDR || code == WIRE_NACK_DATA)
    {
        i2c_stop_generate(i2c);
        i2c_flag_clear(i2c, I2C_ACKFAIL_FLAG);
        if (waitStopSent() != WIRE_OK)
        {
            reinit();
        }
        i2c_ack_enable(i2c, FALSE);
        i2c_master_receive_ack_set(i2c, I2C_MASTER_ACK_CURRENT);
    }
    else
    {
        /* timeout, bus error or lost arbitration: start again from a clean block */
        reinit();
    }
    busHeld = false;
    return code;
}

/* START (or repeated START) and the address. On success ADDR7F is set and not
   yet cleared. */
uint8_t TwoWire::start(uint8_t address, bool read)
{
    uint8_t result;

    if (!busHeld)
    {
        uint32_t t0 = millis();
        while (i2c_flag_get(i2c, I2C_BUSYF_FLAG) != RESET)
        {
            if ((millis() - t0) > WIRE_TIMEOUT_MS)
            {
                return WIRE_TIMEOUT;
            }
        }
    }
    busHeld = false;

    i2c_flag_clear(i2c, I2C_ACKFAIL_FLAG | I2C_ARLOST_FLAG | I2C_BUSERR_FLAG);
    i2c_master_receive_ack_set(i2c, I2C_MASTER_ACK_CURRENT);
    i2c_ack_enable(i2c, read ? TRUE : FALSE);
    i2c_start_generate(i2c);

    result = waitFlag(I2C_STARTF_FLAG, false);
    if (result != WIRE_OK)
    {
        return result;
    }

    i2c_7bit_address_send(i2c, (uint8_t)(address << 1),
                          read ? I2C_DIRECTION_RECEIVE : I2C_DIRECTION_TRANSMIT);

    result = waitFlag(I2C_ADDR7F_FLAG, true);
    return (result == WIRE_NACK) ? WIRE_NACK_ADDR : result;
}

static inline void clearAddrFlag(i2c_type *i2cx)
{
    /* reading STS1 then STS2 clears ADDR7F */
    uint32_t sts1 = i2cx->sts1;
    uint32_t sts2 = i2cx->sts2;
    (void)sts1;
    (void)sts2;
}

uint8_t TwoWire::masterWrite(uint8_t address, const uint8_t *data, uint8_t length, bool sendStop)
{
    uint8_t result = start(address, false);
    if (result != WIRE_OK)
    {
        return fail(result);
    }
    clearAddrFlag(i2c);

    for (uint8_t i = 0; i < length; i++)
    {
        result = waitFlag(I2C_TDBE_FLAG, true);
        if (result != WIRE_OK)
        {
            return fail(result == WIRE_NACK ? WIRE_NACK_DATA : result);
        }
        i2c_data_send(i2c, data[i]);
    }

    if (length > 0)
    {
        /* TDC: the last byte has gone out and was acknowledged */
        result = waitFlag(I2C_TDC_FLAG, true);
        if (result != WIRE_OK)
        {
            return fail(result == WIRE_NACK ? WIRE_NACK_DATA : result);
        }
    }

    if (sendStop)
    {
        i2c_stop_generate(i2c);
        result = waitStopSent();
        if (result != WIRE_OK)
        {
            return fail(result);
        }
    }
    else
    {
        /* keep the bus: the next transfer starts with a repeated START */
        busHeld = true;
    }
    return WIRE_OK;
}

/* Read length bytes (1 to BUFFER_LENGTH), then STOP. The 1, 2 and 3-or-more
   byte cases are the reference manual's master receiver sequences; the steps
   between clearing ADDR7F (or the last byte) and setting STOP must not be
   delayed by an interrupt, so they run with interrupts off. */
uint8_t TwoWire::masterRead(uint8_t address, uint8_t *data, uint8_t length)
{
    uint8_t result = start(address, true);
    if (result != WIRE_OK)
    {
        return fail(result);
    }

    uint32_t primask;

    if (length == 1)
    {
        i2c_ack_enable(i2c, FALSE);
        primask = __get_PRIMASK();
        __disable_irq();
        clearAddrFlag(i2c);
        i2c_stop_generate(i2c);
        __set_PRIMASK(primask);

        result = waitFlag(I2C_RDBF_FLAG, false);
        if (result != WIRE_OK)
        {
            return fail(result);
        }
        data[0] = i2c_data_receive(i2c);
    }
    else if (length == 2)
    {
        /* ACK bit applies to the next byte: byte 1 is ACKed, byte 2 NACKed */
        i2c_master_receive_ack_set(i2c, I2C_MASTER_ACK_NEXT);
        i2c_ack_enable(i2c, FALSE);
        clearAddrFlag(i2c);

        result = waitFlag(I2C_TDC_FLAG, false);
        if (result != WIRE_OK)
        {
            return fail(result);
        }
        primask = __get_PRIMASK();
        __disable_irq();
        i2c_stop_generate(i2c);
        data[0] = i2c_data_receive(i2c);
        __set_PRIMASK(primask);
        data[1] = i2c_data_receive(i2c);
    }
    else
    {
        uint8_t i = 0;
        clearAddrFlag(i2c);

        while ((uint8_t)(length - i) > 3)
        {
            result = waitFlag(I2C_RDBF_FLAG, false);
            if (result != WIRE_OK)
            {
                return fail(result);
            }
            data[i++] = i2c_data_receive(i2c);
        }

        /* three left: N-2 in the data register, N-1 in the shift register */
        result = waitFlag(I2C_TDC_FLAG, false);
        if (result != WIRE_OK)
        {
            return fail(result);
        }
        i2c_ack_enable(i2c, FALSE);
        primask = __get_PRIMASK();
        __disable_irq();
        data[i++] = i2c_data_receive(i2c);
        __set_PRIMASK(primask);

        result = waitFlag(I2C_TDC_FLAG, false);
        if (result != WIRE_OK)
        {
            return fail(result);
        }
        primask = __get_PRIMASK();
        __disable_irq();
        i2c_stop_generate(i2c);
        data[i++] = i2c_data_receive(i2c);
        __set_PRIMASK(primask);
        data[i++] = i2c_data_receive(i2c);
    }

    result = waitStopSent();
    if (result != WIRE_OK)
    {
        return fail(result);
    }
    i2c_master_receive_ack_set(i2c, I2C_MASTER_ACK_CURRENT);
    return WIRE_OK;
}

void TwoWire::beginTransmission(uint8_t address)
{
    transmitting = true;
    txAddress = address;
    txLength = 0;
    txOverflow = false;
}

uint8_t TwoWire::endTransmission(uint8_t sendStop)
{
    uint8_t result;
    if (!begun)
    {
        result = WIRE_OTHER;
    }
    else if (txOverflow)
    {
        result = WIRE_DATA_TOO_LONG;
    }
    else
    {
        result = masterWrite(txAddress, txBuffer, txLength, sendStop != 0);
    }
    txLength = 0;
    txOverflow = false;
    transmitting = false;
    return result;
}

uint8_t TwoWire::requestFrom(uint8_t address, uint8_t quantity, uint32_t iaddress, uint8_t isize, uint8_t sendStop)
{
    (void)sendStop; /* a read always ends with STOP (see Wire.h) */

    rxIndex = 0;
    rxLength = 0;
    if (!begun)
    {
        return 0;
    }

    if (isize > 0)
    {
        /* internal address (register), most significant byte first, then a
           repeated START for the read */
        if (isize > 4)
        {
            isize = 4;
        }
        beginTransmission(address);
        while (isize-- > 0)
        {
            write((uint8_t)(iaddress >> (isize * 8)));
        }
        if (endTransmission((uint8_t)false) != WIRE_OK)
        {
            return 0;
        }
    }

    if (quantity > BUFFER_LENGTH)
    {
        quantity = BUFFER_LENGTH;
    }
    if (quantity == 0)
    {
        return 0;
    }
    if (masterRead(address, rxBuffer, quantity) != WIRE_OK)
    {
        return 0;
    }
    rxLength = quantity;
    return quantity;
}

uint8_t TwoWire::requestFrom(uint8_t address, uint8_t quantity, uint8_t sendStop)
{
    return requestFrom(address, quantity, (uint32_t)0, (uint8_t)0, sendStop);
}

uint8_t TwoWire::requestFrom(uint8_t address, uint8_t quantity)
{
    return requestFrom(address, quantity, (uint8_t)true);
}

uint8_t TwoWire::requestFrom(int address, int quantity)
{
    return requestFrom((uint8_t)address, (uint8_t)quantity, (uint8_t)true);
}

uint8_t TwoWire::requestFrom(int address, int quantity, int sendStop)
{
    return requestFrom((uint8_t)address, (uint8_t)quantity, (uint8_t)sendStop);
}

size_t TwoWire::write(uint8_t data)
{
    if (!transmitting)
    {
        return 0; /* no slave mode */
    }
    if (txLength >= BUFFER_LENGTH)
    {
        txOverflow = true;
        setWriteError();
        return 0;
    }
    txBuffer[txLength++] = data;
    return 1;
}

size_t TwoWire::write(const uint8_t *data, size_t quantity)
{
    size_t n = 0;
    while (n < quantity && write(data[n]) == 1)
    {
        n++;
    }
    return n;
}

int TwoWire::available(void)
{
    return rxLength - rxIndex;
}

int TwoWire::read(void)
{
    if (rxIndex < rxLength)
    {
        return rxBuffer[rxIndex++];
    }
    return -1;
}

int TwoWire::peek(void)
{
    if (rxIndex < rxLength)
    {
        return rxBuffer[rxIndex];
    }
    return -1;
}

void TwoWire::flush(void)
{
    /* writes go out in endTransmission(); nothing is queued */
}

TwoWire Wire(I2C1, WIRE_SCL_PIN, WIRE_SDA_PIN);

#endif /* AT32F402_405_SERIES */
