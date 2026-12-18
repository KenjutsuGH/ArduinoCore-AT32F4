/*
 * eeprom_write: fills the EEPROM, one byte every 10 ms, with a value made from the
 * address and the run number, then stops. Each write is stored in flash at once, so the
 * values survive a reset, a power loss and a new upload. Read them with eeprom_read.
 *
 * The run number is kept in the last EEPROM byte, so each reset writes a different
 * pattern. A byte written with the value it already holds does not touch the flash.
 * Serial follows Tools > USB (the USB-C port by default). 115200 baud.
 */

#include <EEPROM.h>

const int runAddress = EEPROM.length() - 1;
int address = 0;
byte run;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  delay(2000);  // time to open the Serial Monitor

  run = EEPROM.read(runAddress) + 1;  // a blank EEPROM holds 255, so the first run is 0
  EEPROM.write(runAddress, run);
  Serial.print("Run ");
  Serial.print(run);
  Serial.println(": writing (address + run) % 256 to every byte");
}

void loop() {
  if (address >= runAddress) return;  // done
  EEPROM.write(address, (byte)(address + run));
  if (address % 256 == 0) {
    Serial.print("at address ");
    Serial.println(address);
    digitalWrite(LED_BUILTIN, (address / 256) & 1 ? HIGH : LOW);  // toggles while writing
  }
  address++;
  if (address == runAddress) Serial.println("done");
  delay(10);
}
