/*
 * HelloSerial: prints a greeting and an uptime line once a second, and blinks the LED.
 *
 * Works on both boards of this core:
 *   - AT32F403ACGU7 BlackPill: Serial follows Tools > USB (USB-C port by default,
 *     or USART1 on PA9/PA10 with USB set to "None").
 *   - AT32F405CCT7 CoreBoard: Serial is USART1, TX on PA9 and RX on PA10. Wire a
 *     USB-serial adapter: adapter RX to PA9, adapter TX to PA10, GND to GND.
 * 115200 baud.
 */

#include <Arduino.h>

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  Serial.println();
  Serial.print("Hello from the AT32, F_CPU = ");
  Serial.print(F_CPU / 1000000UL);
  Serial.println(" MHz");
}

void loop() {
  static uint32_t count = 0;
  digitalWrite(LED_BUILTIN, (count & 1) ? HIGH : LOW);
  Serial.print("hello ");
  Serial.print(count++);
  Serial.print(", millis = ");
  Serial.println(millis());
  delay(1000);
}
