/*
 * eeprom_clear: sets every EEPROM byte to 0, then blinks the LED.
 *
 * EEPROM.begin(n) keeps the writes in RAM and commit() stores them in one step, which
 * costs one flash page write instead of 4096 single-byte log entries. Without begin(n)
 * each write() would be stored at once, as on an AVR; the result is the same.
 * Serial follows Tools > USB (the USB-C port by default). 115200 baud.
 */

#include <EEPROM.h>

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  delay(2000);  // time to open the Serial Monitor

  EEPROM.begin(EEPROM.length());
  for (int i = 0; i < EEPROM.length(); i++) {
    EEPROM.write(i, 0);
  }
  bool ok = EEPROM.commit();

  Serial.println(ok ? "EEPROM cleared" : "EEPROM clear FAILED");
}

void loop() {
  digitalWrite(LED_BUILTIN, (millis() / 500) & 1 ? HIGH : LOW);
}
