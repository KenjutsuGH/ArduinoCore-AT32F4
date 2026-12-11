/*
 * ClockCheck405: the first check for the WeAct AT32F405 core board (T007), the F405
 * counterpart of ClockCheck.
 *
 * Prints system_core_clock and the bus clocks from crm_clocks_freq_get(), decodes the
 * PLL, LDO and flash wait-state registers, counts CPU cycles against millis() over 5 s,
 * checks micros() against millis() and delayMicroseconds(10000), then blinks the LED
 * (PC13) once a second and prints a line each second with the KEY (PF11) state.
 *
 * Board: "AT32F405CCT7 CoreBoard (WeAct)", Tools > CPU speed: any of 72 to 216 MHz.
 * Serial is USART1: TX on PA9, RX on PA10, 115200 baud. Wire a USB-serial adapter:
 * adapter RX to PA9, adapter TX to PA10, GND to GND.
 *
 * What to compare between speeds:
 *   - "system_core_clock", "F_CPU" and "cycles / s" all match the CPU speed menu.
 *   - PLL: 12 MHz x NS / MS / FP gives the menu speed; USB clock 48 MHz.
 *   - "micros - millis" stays within a few microseconds; delayMicroseconds(10000) is
 *     close to 10000 us.
 *   - the LED blinks once a second and the KEY reads 1 while it is held.
 */

#include <Arduino.h>

#ifndef AT32F402_405_SERIES
#error "ClockCheck405 is for the AT32F405CCT7 CoreBoard; use ClockCheck on the AT32F403A"
#endif

#define HEXT_HZ 12000000UL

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

static void enableCycleCounter()
{
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  DWT->CYCCNT = 0;
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(USER_BTN, INPUT);
  Serial.begin(115200);
  delay(100);

  Serial.println();
  Serial.println("ClockCheck405 (WeAct AT32F405 core board)");
  Serial.print("F_CPU: ");
  Serial.println((uint32_t)F_CPU);
  printMHz("system_core_clock: ", system_core_clock);

  crm_clocks_freq_type clocks;
  crm_clocks_freq_get(&clocks);
  printMHz("sclk: ", clocks.sclk_freq);
  printMHz("ahb:  ", clocks.ahb_freq);
  printMHz("apb2: ", clocks.apb2_freq);
  printMHz("apb1: ", clocks.apb1_freq);

  static const uint8_t fuDiv[8] = {11, 13, 12, 14, 16, 18, 20, 11};
  uint32_t ns = CRM->pllcfg_bit.pllns;
  uint32_t ms = CRM->pllcfg_bit.pllms;
  uint32_t fp = CRM->pllcfg_bit.pllfp ? CRM->pllcfg_bit.pllfp * 2UL : 1UL;
  uint32_t fu = fuDiv[CRM->pllcfg_bit.pllfu];
  Serial.print("PLL: source ");
  Serial.print(CRM->pllcfg_bit.pllrcs ? "HEXT" : "HICK");
  Serial.print(", NS ");
  Serial.print(ns);
  Serial.print(", MS ");
  Serial.print(ms);
  Serial.print(", FP /");
  Serial.print(fp);
  Serial.print(", FU /");
  Serial.println(fu);
  printMHz("PLL output (12 MHz x NS / MS / FP): ", HEXT_HZ / ms * ns / fp);
  printMHz("USB clock  (12 MHz x NS / MS / FU): ", HEXT_HZ / ms * ns / fu);
  Serial.print("system clock is ");
  Serial.println(CRM->cfg_bit.sclksts == 2 ? "PLL" : "not the PLL");
  Serial.print("LDO setting: ");
  Serial.println(PWC->ldoov_bit.ldoovsel == 3 ? "1.3 V" : (PWC->ldoov_bit.ldoovsel == 2 ? "1.2 V" : "1.1 V"));
  Serial.print("flash wait states: ");
  Serial.println(FLASH->psr_bit.wtcyc);

  /* cycles and micros() against millis() over 5 s */
  enableCycleCounter();
  uint32_t m0 = millis();
  while (millis() == m0) {
  }
  m0 = millis();
  uint32_t u0 = micros();
  uint32_t c0 = DWT->CYCCNT;
  while (millis() - m0 < 5000UL) {
  }
  uint32_t c1 = DWT->CYCCNT;
  uint32_t u1 = micros();
  Serial.print("cycles / s over 5 s: ");
  Serial.println((c1 - c0) / 5UL);
  Serial.print("micros - millis over 5 s: ");
  Serial.print((int32_t)((u1 - u0) - 5000000UL));
  Serial.println(" us");

  uint32_t d0 = micros();
  delayMicroseconds(10000);
  Serial.print("delayMicroseconds(10000): ");
  Serial.print(micros() - d0);
  Serial.println(" us");
}

void loop() {
  static uint32_t seconds = 0;
  digitalWrite(LED_BUILTIN, (seconds & 1) ? HIGH : LOW);
  Serial.print("t = ");
  Serial.print(seconds++);
  Serial.print(" s, millis = ");
  Serial.print(millis());
  Serial.print(", KEY = ");
  Serial.println(digitalRead(USER_BTN));
  delay(1000);
}
