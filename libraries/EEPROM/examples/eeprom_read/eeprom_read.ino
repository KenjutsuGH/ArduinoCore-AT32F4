/*
 * eeprom_read: prints every EEPROM byte as "address<TAB>value", then starts again.
 *
 * A blank EEPROM reads 255 (0xFF) everywhere. Run eeprom_write first to see other values.
 * Serial follows Tools > USB (the USB-C port by default). 115200 baud.
 */

#include <EEPROM.h>

int address = 0;

void setup() {
  Serial.begin(115200);
  delay(2000);  // time to open the Serial Monitor
  Serial.print("EEPROM length: ");
  Serial.println(EEPROM.length());
}

void loop() {
  byte value = EEPROM.read(address);

  Serial.print(address);
  Serial.print('\t');
  Serial.println(value, DEC);

  address++;
  if (address == EEPROM.length()) {
    address = 0;
    Serial.println("-- end, starting again --");
    delay(5000);
  }
  delay(20);
}
