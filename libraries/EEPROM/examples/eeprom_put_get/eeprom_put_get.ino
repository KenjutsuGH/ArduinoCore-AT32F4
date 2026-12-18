/*
 * eeprom_put_get: stores a float and a struct with EEPROM.put() and reads them back with
 * EEPROM.get(). On the next reset it shows what the previous run stored, so you can see the
 * values survive a reset, a power loss and a new upload.
 *
 * put() stores the whole object in one step: after a power loss during put() the EEPROM
 * holds either all of the old object or all of the new one. Bytes that do not change are
 * not written again. Serial follows Tools > USB (the USB-C port by default). 115200 baud.
 */

#include <EEPROM.h>

struct Settings {
  uint32_t magic;  // tells a stored Settings from a blank EEPROM
  uint32_t boots;
  float calibration;
  char name[12];
};

const uint32_t settingsMagic = 0x53455431;  // "SET1"
const int floatAddress = 0;
const int settingsAddress = floatAddress + sizeof(float);

void setup() {
  Serial.begin(115200);
  delay(2000);  // time to open the Serial Monitor

  float lastFloat;
  EEPROM.get(floatAddress, lastFloat);
  Settings settings;
  EEPROM.get(settingsAddress, settings);

  if (settings.magic != settingsMagic) {
    Serial.println("No settings stored yet.");
    settings.magic = settingsMagic;
    settings.boots = 0;
    settings.calibration = 1.0f;
    strncpy(settings.name, "BlackPill", sizeof(settings.name));
  } else {
    Serial.print("Stored float: ");
    Serial.println(lastFloat, 4);
    Serial.print("Stored settings: boots = ");
    Serial.print(settings.boots);
    Serial.print(", calibration = ");
    Serial.print(settings.calibration, 4);
    Serial.print(", name = ");
    Serial.println(settings.name);
  }

  settings.boots++;
  settings.calibration *= 1.5f;
  EEPROM.put(floatAddress, 123.456f * settings.boots);
  EEPROM.put(settingsAddress, settings);

  Settings check;
  EEPROM.get(settingsAddress, check);
  Serial.print("Now stored: boots = ");
  Serial.print(check.boots);
  Serial.print(", calibration = ");
  Serial.println(check.calibration, 4);
  Serial.println("Press reset (or unplug and replug) to see the values again.");
}

void loop() {}
