/*
 * I2CScanner: lists the I2C devices on Wire every 5 s, at 100 kHz and at 400 kHz.
 *
 * Wiring (AT32F403A BlackPill): SCL to PB6, SDA to PB7, plus 3.3 V and GND. The bus
 * needs pull-up resistors on SCL and SDA (most breakout boards have them; otherwise
 * 4.7 kohm to 3.3 V on each line). To scan Wire2 (PB10 SCL, PB11 SDA) instead,
 * change SCAN_BUS below. On the AT32F405 board Wire is the software master on the
 * same pins and the 400 kHz pass runs at the software master's own speed.
 *
 * Serial follows Tools > USB on the BlackPill (the USB-C port by default); on the
 * F405 board it is USART1 (PA9 TX, PA10 RX), 115200 baud.
 *
 * For each pass it prints the addresses that answered, how many addresses gave
 * each endTransmission() result, and how long the pass took. Results:
 * 0 found, 2 no answer (NACK), 4 other error, 5 timeout (bus stuck or no pull-ups).
 */

#include <Wire.h>

#define SCAN_BUS Wire        // or Wire2 on the BlackPill

static void scan(uint32_t clock) {
  uint8_t found = 0;
  uint8_t results[6] = {0, 0, 0, 0, 0, 0};

  SCAN_BUS.setClock(clock);
  Serial.print("Scan at ");
  Serial.print(clock / 1000);
  Serial.print(" kHz:");

  uint32_t t0 = micros();
  for (uint8_t address = 1; address < 127; address++) {
    SCAN_BUS.beginTransmission(address);
    uint8_t result = SCAN_BUS.endTransmission();
    if (result < 6) {
      results[result]++;
    }
    if (result == 0) {
      Serial.print(" 0x");
      if (address < 16) {
        Serial.print('0');
      }
      Serial.print(address, HEX);
      found++;
    }
  }
  uint32_t elapsed = micros() - t0;

  if (found == 0) {
    Serial.print(" no devices");
  }
  Serial.println();
  Serial.print("  results: 0 x");
  Serial.print(results[0]);
  Serial.print(", 2 x");
  Serial.print(results[2]);
  Serial.print(", 4 x");
  Serial.print(results[4]);
  Serial.print(", 5 x");
  Serial.print(results[5]);
  Serial.print("; ");
  Serial.print(elapsed / 1000);
  Serial.println(" ms");
}

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 10000) {
    // wait up to 10 s for the Serial Monitor (USB)
  }
  Serial.println();
  Serial.print("I2CScanner, F_CPU = ");
  Serial.print(F_CPU / 1000000UL);
  Serial.println(" MHz");
  SCAN_BUS.begin();
}

void loop() {
  scan(100000);
  scan(400000);
  Serial.println();
  delay(5000);
}
