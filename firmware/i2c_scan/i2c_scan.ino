/*
  ==============================================================================
   Project       : NFC Card Lite - PCB Business Card (NTAG 5 link)
   Version       : 1.0
   Board         : Arduino-compatible board with I2C
   File          : i2c_scan.ino
   Author        : [JustElectronicX] (https://github.com/JustElectronicX)
   Created On    : [08-10-2026]
   Description   : Scans the I2C bus and prints the address of every
                   device that answers.
   Comment       : - NTAG 5 link (NTP53321) default address is 0x54
                   - Scan repeats every 3 seconds

   Status        : [add tested board here]

   Purpose       :
     Quick wiring check: confirms that the NFC chip on the card answers over I2C
     before running the energy harvesting sketches.

   Features:
     - Scans addresses 0x08 to 0x77
     - Marks the NTAG 5 default address in the output
     - Reports bus errors and hints when no device is found
     - Serial Monitor output (baud: 115200)

   Supported Boards:
     - Arduino-compatible boards with I2C (3.3 V recommended)
     - For 5 V boards, check the VCC limits in the NTP53321 datasheet first

   Pin Usage:
     - SDA -> card SDA pad
     - SCL -> card SCL pad
     - VCC -> card VCC pad
     - GND -> card GND pad
     - Pull-ups (about 4.7 k) from SDA and SCL to VCC

   Dependencies:
     - Wire (built in)

  ------------------------------------------------------------------------------
  ==============================================================================
*/

#include <Wire.h>

void setup() {
  Serial.begin(115200);
  while (!Serial) {}
  Wire.begin();
}

void loop() {
  uint8_t found = 0;
  Serial.println(F("Scanning..."));

  for (uint8_t addr = 0x08; addr < 0x78; addr++) {
    Wire.beginTransmission(addr);
    uint8_t err = Wire.endTransmission();

    if (err == 0) {
      Serial.print(F("  Device found at 0x"));
      if (addr < 0x10) Serial.print('0');
      Serial.print(addr, HEX);
      if (addr == 0x54) Serial.print(F("  <- NTAG 5 default address"));
      Serial.println();
      found++;
    } else if (err == 4) {
      Serial.print(F("  Bus error at 0x"));
      Serial.println(addr, HEX);
    }
  }

  if (found == 0) {
    Serial.println(F("  No devices found. Check VCC, GND, pull-ups and SDA/SCL."));
  }
  Serial.println();
  delay(3000);
}
