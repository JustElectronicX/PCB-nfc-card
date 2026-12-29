/*
  ==============================================================================
   Project       : NFC Card Lite - PCB Business Card (NTAG 5 link)
   Version       : 1.0
   Board         : ESP32
   File          : ntag5_write_eh.ino
   Author        : [JustElectronicX] (https://github.com/JustElectronicX)
   Created On    : [12-10-2026]
   Description   : Enables energy harvesting at 3 V on the NXP NTAG 5 link
                   (NTP53321) over I2C.
   Comment       : - WARNING: writes at startup without asking. The "type y"
                     confirmation in setup() is commented out
                   - Power-cycle the card afterwards: the new setting is
                     loaded at power-on
                   - Keep phones and NFC readers away from the antenna
                     while this runs

   Status        : Working (tested values are listed at NEW_EH_CONFIG)

   Purpose       :
     Sets the energy harvesting configuration so the card can power its LED from
     the NFC field of a phone.

   Features:
     - Sanity check: reads block 0x103E and expects the I2C address (0x54) in
       byte 0. If that fails, it refuses to write anything
     - Shows the EH_CONFIG block (0x103D) before and after the write
     - Changes only byte 0, bytes 1-3 are written back unchanged
     - Skips the write if the value is already set
     - Serial Monitor output (baud: 115200)

   Supported Boards:
     - ESP32

   Pin Usage:
     - SDA -> GPIO21
     - SCL -> GPIO22
     - VCC -> 3V3
     - GND -> GND

   Dependencies:
     - Wire (built in)

  ------------------------------------------------------------------------------
  ==============================================================================
*/

#include <Wire.h>

const uint8_t  NTAG_ADDR       = 0x54;
const uint16_t EH_CONFIG_BLOCK = 0x103D;
const uint16_t I2C_ADDR_BLOCK  = 0x103E;

// EH_CONFIG byte 0:
//   bits 6-4 minimum current (000 = >0.4 mA)
//   bit  3   disable power check (0 = check active)
//   bits 2-1 output voltage (00 = 1.8 V, 01 = 2.4 V, 10 = 3 V)
//   bit  0   harvesting enable
// 0x05 = 3 V, harvesting on, power check active, >0.4 mA (easiest to reach).
// 0x00 = factory default: harvesting off.
// 0x75 = 3 V, >12.5 mA: too heavy for a phone, the card stopped being detected.
// const uint8_t NEW_EH_CONFIG = 0x05; //passed 0.4mA
// const uint8_t NEW_EH_CONFIG = 0x75; //failed 12.5mA
// const uint8_t NEW_EH_CONFIG = 0x65; //failed 9.0mA
// const uint8_t NEW_EH_CONFIG = 0x55; //failed 6.5mA
// const uint8_t NEW_EH_CONFIG = 0x45; //failed 4.0mA
const uint8_t NEW_EH_CONFIG = 0x35; //passed 0.6mA

bool readBlock(uint16_t addr, uint8_t *buf) {
  Wire.beginTransmission(NTAG_ADDR);
  Wire.write(addr >> 8);
  Wire.write(addr & 0xFF);
  if (Wire.endTransmission() != 0) return false;
  if (Wire.requestFrom(NTAG_ADDR, (uint8_t)4) != 4) return false;
  for (uint8_t i = 0; i < 4; i++) buf[i] = Wire.read();
  return true;
}

bool writeBlock(uint16_t addr, const uint8_t *buf) {
  Wire.beginTransmission(NTAG_ADDR);
  Wire.write(addr >> 8);
  Wire.write(addr & 0xFF);
  for (uint8_t i = 0; i < 4; i++) Wire.write(buf[i]);
  if (Wire.endTransmission() != 0) return false;
  delay(20);  // EEPROM programming time
  return true;
}

void printBlock(const char *label, const uint8_t *b) {
  Serial.print(label);
  for (uint8_t i = 0; i < 4; i++) {
    Serial.print(F(" 0x"));
    if (b[i] < 0x10) Serial.print('0');
    Serial.print(b[i], HEX);
  }
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {}
  Wire.begin();
  delay(500);

  uint8_t check[4];
  if (!readBlock(I2C_ADDR_BLOCK, check)) {
    Serial.println(F("Could not read block 0x103E. Nothing written."));
    return;
  }
  printBlock("Block 0x103E (expect 0x54 first):", check);
  if ((check[0] & 0x7F) != NTAG_ADDR) {
    Serial.println(F("Sanity check failed: reads are not trustworthy. Nothing written."));
    return;
  }

  uint8_t block[4];
  if (!readBlock(EH_CONFIG_BLOCK, block)) {
    Serial.println(F("Could not read EH_CONFIG. Nothing written."));
    return;
  }
  printBlock("EH_CONFIG block before:", block);

  if (block[0] == NEW_EH_CONFIG) {
    Serial.println(F("Already set. Nothing to do."));
    return;
  }

  Serial.print(F("Type y and press Enter to write byte 0 = 0x"));
  Serial.println(NEW_EH_CONFIG, HEX);
  // while (true) {
  //   if (Serial.available()) {
  //     char c = Serial.read();
  //     if (c == 'y' || c == 'Y') break;
  //     if (c == 'n' || c == 'N') {
  //       Serial.println(F("Cancelled. Nothing written."));
  //       return;
  //     }
  //   }
  //   delay(10);
  // }

  block[0] = NEW_EH_CONFIG;  // bytes 1-3 are written back unchanged
  if (!writeBlock(EH_CONFIG_BLOCK, block)) {
    Serial.println(F("Write was not acknowledged."));
    return;
  }

  uint8_t after[4];
  if (!readBlock(EH_CONFIG_BLOCK, after)) {
    Serial.println(F("Write sent, but the read-back failed."));
    return;
  }
  printBlock("EH_CONFIG block after: ", after);
  if (after[0] == NEW_EH_CONFIG) {
    Serial.println(F("Done. Power-cycle the card, then test with a phone."));
  } else {
    Serial.println(F("Value did not change. The config area may be locked."));
  }
}

void loop() {}
