/*
 * USBSerial: Serial over the AT32F403A's USB device port (USB CDC ACM).
 *
 * ArduinoCore-AT32F4 (KenjutsuGH fork), T003. MIT licence, as the rest of this core.
 * Uses Artery's USB device stack and CDC class in cores/arduino/usb (Artery licence).
 *
 * Data path:
 *   host -> bulk OUT (64-byte packets) -> rx ring -> read()
 *   write() -> tx ring -> bulk IN (64-byte packets) -> host
 * The OUT endpoint is re-armed only when the rx ring has room for a whole packet, so
 * the host is held off (NAK) instead of losing bytes when the sketch reads slowly.
 * The rings are filled and emptied from the USB interrupt, and from the sketch with
 * the USB interrupt masked, so the two never run Artery's code at the same time.
 */
#ifdef USBCON

#include "USBSerial.h"
#include "usb/usbd_core.h"
#include "usb/usbd_int.h"
#include "usb/cdc_class.h"
#include "usb/cdc_desc.h"

#define USB_SERIAL_IRQn   USBFS_MAPL_IRQn   /* USB low priority, remapped off the CAN1 line */
#define RX_MASK           (USB_SERIAL_RX_BUFFER_SIZE - 1)
#define TX_MASK           (USB_SERIAL_TX_BUFFER_SIZE - 1)

#if (USB_SERIAL_RX_BUFFER_SIZE & RX_MASK) || (USB_SERIAL_TX_BUFFER_SIZE & TX_MASK)
#  error "USB_SERIAL_RX_BUFFER_SIZE and USB_SERIAL_TX_BUFFER_SIZE must be powers of two"
#endif
#if USB_SERIAL_RX_BUFFER_SIZE < USBD_CDC_OUT_MAXPACKET_SIZE
#  error "USB_SERIAL_RX_BUFFER_SIZE must hold at least one USB packet"
#endif

USBSerial Serial;

static usbd_core_type usbDevice;

static uint8_t rxBuffer[USB_SERIAL_RX_BUFFER_SIZE];
static volatile uint16_t rxHead;   /* written by the USB side */
static volatile uint16_t rxTail;   /* written by the sketch side */

static uint8_t txBuffer[USB_SERIAL_TX_BUFFER_SIZE];
static volatile uint16_t txHead;   /* written by the sketch side */
static volatile uint16_t txTail;   /* written by the USB side */
static volatile bool txLastPacketFull;  /* a full packet ends a transfer only after a zero-length one */
static bool txStalled;             /* the host stopped reading: drop instead of waiting again */

static inline cdc_struct_type *cdc(void)
{
    return (cdc_struct_type *)cdc_class_handler.pdata;
}

static inline bool usbConfigured(void)
{
    return usbDevice.conn_state == USB_CONN_STATE_CONFIGURED;
}

/* Move a received packet into the rx ring if it fits, and re-arm the OUT endpoint */
static void serviceRx(void)
{
    if (!cdc()->g_rx_completed)
    {
        return;
    }
    uint16_t space = USB_SERIAL_RX_BUFFER_SIZE - (uint16_t)(rxHead - rxTail);
    if (space < USBD_CDC_OUT_MAXPACKET_SIZE)
    {
        return;   /* read() calls again once there is room */
    }
    uint8_t packet[USBD_CDC_OUT_MAXPACKET_SIZE];
    uint16_t length = usb_vcp_get_rxdata(&usbDevice, packet);
    uint16_t head = rxHead;
    for (uint16_t i = 0; i < length; i++)
    {
        rxBuffer[(uint16_t)(head + i) & RX_MASK] = packet[i];
    }
    __DMB();   /* data before the index that publishes it */
    rxHead = head + length;
}

/* Start the next IN packet when the endpoint is free */
static void serviceTx(void)
{
    if (!usbConfigured() || !cdc()->g_tx_completed)
    {
        return;
    }
    uint8_t packet[USBD_CDC_IN_MAXPACKET_SIZE];
    uint16_t used = (uint16_t)(txHead - txTail);
    if (used == 0)
    {
        if (txLastPacketFull)
        {
            txLastPacketFull = false;
            usb_vcp_send_data(&usbDevice, packet, 0);
        }
        return;
    }
    uint16_t length = (used < USBD_CDC_IN_MAXPACKET_SIZE) ? used : USBD_CDC_IN_MAXPACKET_SIZE;
    uint16_t tail = txTail;
    for (uint16_t i = 0; i < length; i++)
    {
        packet[i] = txBuffer[(uint16_t)(tail + i) & TX_MASK];
    }
    __DMB();   /* take the bytes before their slots are handed back to write() */
    txTail = tail + length;
    txLastPacketFull = (length == USBD_CDC_IN_MAXPACKET_SIZE);
    usb_vcp_send_data(&usbDevice, packet, length);   /* copies into USB memory now */
}

/* Run the service routines from the sketch side, with the USB interrupt held off */
static void serviceFromSketch(void)
{
    NVIC_DisableIRQ(USB_SERIAL_IRQn);
    __DSB();
    __ISB();
    serviceRx();
    serviceTx();
    NVIC_EnableIRQ(USB_SERIAL_IRQn);
}

extern "C" void USBFS_MAPL_IRQHandler(void)
{
    usbd_irq_handler(&usbDevice);
    serviceRx();
    serviceTx();
}

/* Artery's stack calls these (remote wakeup only) */
extern "C" void usb_delay_ms(uint32_t ms)
{
    delay_ms(ms);
}

extern "C" void usb_delay_us(uint32_t us)
{
    delay_us(us);
}

/*
 * USB needs 48 MHz. The PLL divider reaches /4 at most, so 72, 120, 144 and 192 MHz
 * divide the PLL; 216 and 240 MHz use the internal 48 MHz HICK, trimmed by the ACC
 * against the host's 1 ms start-of-frame (Artery's usb_clock48m_select(USB_CLK_HICK)).
 */
static void usbClockSelect(void)
{
    switch (system_core_clock)
    {
    case 48000000:
        crm_usb_clock_div_set(CRM_USB_DIV_1);
        break;
    case 72000000:
        crm_usb_clock_div_set(CRM_USB_DIV_1_5);
        break;
    case 96000000:
        crm_usb_clock_div_set(CRM_USB_DIV_2);
        break;
    case 120000000:
        crm_usb_clock_div_set(CRM_USB_DIV_2_5);
        break;
    case 144000000:
        crm_usb_clock_div_set(CRM_USB_DIV_3);
        break;
    case 168000000:
        crm_usb_clock_div_set(CRM_USB_DIV_3_5);
        break;
    case 192000000:
        crm_usb_clock_div_set(CRM_USB_DIV_4);
        break;
    default:
        crm_usb_clock_source_select(CRM_USB_CLOCK_SOURCE_HICK);
        crm_periph_clock_enable(CRM_ACC_PERIPH_CLOCK, TRUE);
        acc_write_c1(7980);
        acc_write_c2(8000);
        acc_write_c3(8020);
        acc_calibration_mode_enable(ACC_CAL_HICKTRIM, TRUE);
        return;
    }
    crm_usb_clock_source_select(CRM_USB_CLOCK_SOURCE_PLL);
}

/* Called from Core_Init(), after the system clock is set and before setup() */
extern "C" void USBSerial_Init(void)
{
    usbClockSelect();
    crm_periph_clock_enable(CRM_USB_PERIPH_CLOCK, TRUE);
    crm_usb_interrupt_remapping_set(CRM_USB_INT73_INT74);
    nvic_irq_enable(USB_SERIAL_IRQn, USB_SERIAL_PREEMPTIONPRIORITY, USB_SERIAL_SUBPRIORITY);
    usbd_core_init(&usbDevice, USB, &cdc_class_handler, &cdc_desc_handler, 0);
    usbd_connect(&usbDevice);
}

int USBSerial::available(void)
{
    if (cdc()->g_rx_completed)
    {
        serviceFromSketch();
    }
    return (uint16_t)(rxHead - rxTail);
}

int USBSerial::peek(void)
{
    if (available() == 0)
    {
        return -1;
    }
    return rxBuffer[rxTail & RX_MASK];
}

int USBSerial::read(void)
{
    if (available() == 0)
    {
        return -1;
    }
    uint16_t tail = rxTail;
    uint8_t c = rxBuffer[tail & RX_MASK];
    __DMB();   /* take the byte before its slot is handed back to the USB side */
    rxTail = tail + 1;
    if (cdc()->g_rx_completed)
    {
        serviceFromSketch();   /* a packet waits for room: take it now */
    }
    return c;
}

int USBSerial::availableForWrite(void)
{
    return USB_SERIAL_TX_BUFFER_SIZE - (uint16_t)(txHead - txTail);
}

size_t USBSerial::write(uint8_t c)
{
    return write(&c, 1);
}

size_t USBSerial::write(const uint8_t *buffer, size_t size)
{
    if (!usbConfigured())
    {
        return 0;   /* no host: drop, never wait */
    }
    size_t done = 0;
    uint32_t start = millis();
    while (done < size)
    {
        uint16_t head = txHead;
        uint16_t space = USB_SERIAL_TX_BUFFER_SIZE - (uint16_t)(head - txTail);
        if (space > 0)
        {
            size_t count = size - done;
            if (count > space)
            {
                count = space;
            }
            for (size_t i = 0; i < count; i++)
            {
                txBuffer[(uint16_t)(head + i) & TX_MASK] = buffer[done + i];
            }
            __DMB();   /* data before the index that publishes it */
            txHead = head + (uint16_t)count;
            done += count;
            txStalled = false;
            start = millis();
            serviceFromSketch();
            continue;
        }
        /* Full: wait for the host, but only once while it is not reading */
        if (txStalled || !usbConfigured() || (millis() - start) >= USB_SERIAL_WRITE_TIMEOUT)
        {
            txStalled = true;
            break;
        }
        serviceFromSketch();
    }
    return done;
}

void USBSerial::flush(void)
{
    uint32_t start = millis();
    while (usbConfigured() && !txStalled)
    {
        if (txHead == txTail && !txLastPacketFull && cdc()->g_tx_completed)
        {
            return;
        }
        serviceFromSketch();
        if ((millis() - start) >= USB_SERIAL_WRITE_TIMEOUT)
        {
            txStalled = true;
            return;
        }
    }
}

USBSerial::operator bool(void)
{
    return usbConfigured() && (cdc()->ctrl_line_state & 0x01);
}

uint32_t USBSerial::baud(void)
{
    return cdc()->linecoding.bitrate;
}

bool USBSerial::dtr(void)
{
    return (cdc()->ctrl_line_state & 0x01) != 0;
}

bool USBSerial::rts(void)
{
    return (cdc()->ctrl_line_state & 0x02) != 0;
}

#endif /* USBCON */
