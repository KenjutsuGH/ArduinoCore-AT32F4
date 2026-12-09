/*
 * ClockCheck: shows what clock the WeAct AT32F403A BlackPill runs at under this core.
 *
 * Prints system_core_clock and the bus clocks from crm_clocks_freq_get(), decodes the
 * clock registers, checks micros() against millis() over 5 s, times a fixed busy loop,
 * then blinks PC13 once a second and prints a line each second.
 *
 * Board: "AT32F403ACGU7 BlackPill Boards", Tools > CPU speed: any of 72 to 240 MHz.
 * Serial follows Tools > USB:
 *   - "CDC (Serial over USB)" (default): the USB-C port. Open the board's port
 *     (/dev/cu.usbmodem... on a Mac) in the Serial Monitor; the sketch waits up to
 *     10 s for it before printing.
 *   - "None": USART1, TX on PA9 and RX on PA10, 115200 baud. Wire a USB-serial
 *     adapter: adapter RX to PA9, adapter TX to PA10, GND to GND.
 * Without either, read the clockCheck* globals below over SWD with a debugger.
 *
 * What to compare between speeds:
 *   - "system_core_clock" and "F_CPU" both match the CPU speed menu.
 *   - "busy loop" time: about 3.3x shorter at 240 MHz than at 72 MHz,
 *     with the same "cycles per pass".
 *   - "micros - millis" stays within a few microseconds at every speed.
 *   - the once-a-second lines keep pace with the Serial Monitor's own timestamps.
 */

#include <Arduino.h>

#define AT32_HEXT_HZ       8000000UL
#define BUSY_LOOP_PASSES   2000000UL

static volatile uint32_t busyCounter;

// The results are also kept here, so a debugger can read them over SWD
// when no serial adapter is wired (for example: pyocd commander, read32).
volatile int32_t  clockCheckMicrosMinusMillis = 0x7FFFFFFF;  // us over 5 s
volatile uint32_t clockCheckCyclesPerSecond = 0;            // from DWT over 5 s
volatile uint32_t clockCheckDelay10msUs = 0;                // delayMicroseconds(10000) by micros()
volatile uint32_t clockCheckBusyLoopUs = 0;                 // busy loop time
volatile uint32_t clockCheckDone = 0;                       // 1 when setup() has finished

static uint32_t at32PllMult()
{
  uint32_t code = CRM->cfg_bit.pllmult_l | (CRM->cfg_bit.pllmult_h << 4);
  // x2..x15 = code + 2; code 15 = x16; x17..x64 = code + 1
  return (code < 15UL) ? code + 2UL : code + 1UL;
}

static void printMHz(const char *label, uint32_t hz)
{
  Serial.print(label);
  Serial.print(hz / 1000000UL);
  Serial.print('.');
  uint32_t frac = (hz % 1000000UL) / 1000UL;
  if (frac < 100) {
    Serial.print('0');
  }
  if (frac < 10) {
    Serial.print('0');
  }
  Serial.print(frac);
  Serial.println(" MHz");
}

static void printClocks()
{
  crm_clocks_freq_type clocks;
  crm_clocks_freq_get(&clocks);

  printMHz("F_CPU (menu)      = ", F_CPU);
  printMHz("system_core_clock = ", system_core_clock);
  printMHz("SCLK              = ", clocks.sclk_freq);
  printMHz("AHB               = ", clocks.ahb_freq);
  printMHz("APB1              = ", clocks.apb1_freq);
  printMHz("APB2              = ", clocks.apb2_freq);
  printMHz("ADC clock         = ", clocks.adc_freq);

  // Decode the clock registers themselves
  uint32_t sws = CRM->cfg_bit.sclksts;
  Serial.print("SYSCLK source     = ");
  Serial.println(sws == 0 ? "HICK" : (sws == 1 ? "HEXT" : "PLL"));
  if (sws == 2) {
    uint32_t mult = at32PllMult();
    bool fromHext = CRM->cfg_bit.pllrcs;
    bool hextDiv = CRM->cfg_bit.pllhextdiv;
    Serial.print("PLL               = ");
    Serial.print(fromHext ? "HEXT" : "HICK/2");
    if (fromHext && hextDiv) {
      Serial.print("/div");
    }
    Serial.print(" x");
    Serial.print(mult);
    Serial.print(", PLLRANGE ");
    Serial.println(CRM->cfg_bit.pllrange ? ">72 MHz" : "<=72 MHz");
    if (fromHext && !hextDiv) {
      printMHz("SYSCLK (registers)= ", AT32_HEXT_HZ * mult);
    }
  }
}

// Called before each measurement: a debugger that detaches after flashing can
// switch the trace block (and with it the cycle counter) off again.
static void startCycleCounter()
{
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

static void checkMicrosAgainstMillis()
{
  Serial.println("micros() against millis() over 5 s ...");
  startCycleCounter();
  uint32_t m0 = millis();
  while (millis() == m0) {
  }
  m0 = millis();
  uint32_t u0 = micros();
  uint32_t c0 = DWT->CYCCNT;
  while (millis() - m0 < 5000UL) {
  }
  uint32_t du = micros() - u0;
  uint32_t dc = DWT->CYCCNT - c0;
  int32_t diff = (int32_t)du - 5000000L;
  clockCheckMicrosMinusMillis = diff;
  clockCheckCyclesPerSecond = dc / 5UL;
  Serial.print("  micros elapsed  = ");
  Serial.print(du);
  Serial.print(" us (micros - millis = ");
  Serial.print(diff);
  Serial.print(" us) ");
  Serial.println((diff > -1000 && diff < 1000) ? "OK" : "MISMATCH");
  // The cycle counter runs at the core clock: 5 s should be system_core_clock * 5 cycles
  printMHz("  CPU cycles / 5 s= ", dc / 5UL);
}

static void checkDelayMicroseconds()
{
  startCycleCounter();
  uint32_t u0 = micros();
  uint32_t c0 = DWT->CYCCNT;
  delayMicroseconds(10000);
  uint32_t du = micros() - u0;
  uint32_t dc = DWT->CYCCNT - c0;
  clockCheckDelay10msUs = du;
  Serial.print("delayMicroseconds(10000) = ");
  Serial.print(du);
  Serial.print(" us by micros(), ");
  Serial.print(dc / (system_core_clock / 1000000UL));
  Serial.println(" us by CPU cycles");
}

static void timeBusyLoop()
{
  busyCounter = 0;
  startCycleCounter();
  uint32_t u0 = micros();
  uint32_t c0 = DWT->CYCCNT;
  for (uint32_t i = 0; i < BUSY_LOOP_PASSES; i++) {
    busyCounter++;
  }
  uint32_t du = micros() - u0;
  uint32_t dc = DWT->CYCCNT - c0;
  clockCheckBusyLoopUs = du;
  Serial.print("busy loop         = ");
  Serial.print(du);
  Serial.print(" us for ");
  Serial.print(BUSY_LOOP_PASSES);
  Serial.println(" passes");
  Serial.print("cycles per pass   = ");
  Serial.print(dc / BUSY_LOOP_PASSES);
  Serial.print('.');
  Serial.println((dc % BUSY_LOOP_PASSES) * 10UL / BUSY_LOOP_PASSES);
}

void setup()
{
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);   // USB CDC, or USART1 (TX PA9, RX PA10) with Tools > USB = None
#ifdef USBCON
  // Wait for the host to open the port (DTR), so the first lines are not lost
  uint32_t waitStart = millis();
  while (!Serial && millis() - waitStart < 10000UL) {
  }
#endif
  delay(200);

  Serial.println();
  Serial.println("=== ClockCheck: WeAct AT32F403A BlackPill ===");
#ifdef USBCON
  Serial.println("Serial            = USB CDC");
#else
  Serial.println("Serial            = USART1 (PA9/PA10)");
#endif
  printClocks();
  checkMicrosAgainstMillis();
  checkDelayMicroseconds();
  timeBusyLoop();
  Serial.println("Blinking PC13 once a second; one line per second follows.");
  clockCheckDone = 1;
}

void loop()
{
  static uint32_t next = millis();
  static uint32_t seconds = 0;
  if ((int32_t)(millis() - next) >= 0) {
    next += 1000UL;
    digitalWrite(LED_BUILTIN, LOW);   // PC13 LED is active low
    Serial.print("second ");
    Serial.print(++seconds);
    Serial.print(", millis = ");
    Serial.println(millis());
    delay(100);
    digitalWrite(LED_BUILTIN, HIGH);
  }
}
