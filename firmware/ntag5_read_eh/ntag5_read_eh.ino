/*
  ==============================================================================
   Project       : NFC Card Lite - PCB Business Card (NTAG 5 link)
   Version       : 1.0
   Board         : Arduino-compatible board with I2C
   File          : ntag5_read_eh.ino
   Author        : [JustElectronicX] (https://github.com/JustElectronicX)
   Created On    : [08-10-2026]
   Description   : Reads the energy harvesting configuration of the NXP
                   NTAG 5 link (NTP53321) over I2C and prints the
                   configured voltage and current.
   Comment       : - Chip must be powered on VCC for I2C to work
                     without an NFC field
                   - Read only: nothing is written to the chip

   Status        : [add tested board here]

   Purpose       :
     Shows how energy harvesting is set up on the card, and whether the NFC field
     is strong enough for the configured load.

   Features:
     - Reads the boot-time setting (EH_CONFIG, block 0x103D)
     - Reads the live session register (0x10A7) every 2 seconds
     - Decodes output voltage, minimum current and power check
     - Hold a phone on the antenna to see if "load ok" turns 1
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

const uint8_t  NTAG_ADDR        = 0x54;    // default 7-bit I2C address
const uint16_t EH_CONFIG_BLOCK  = 0x103D;  // config memory: boot-time setting
const uint16_t EH_CONFIG_REG    = 0x10A7;  // session register: live setting

const char *VOLTAGE[] = {"1.8 V", "2.4 V", "3.0 V", "reserved"};
const char *CURRENT[] = {">0.4 mA", ">0.6 mA", ">1.4 mA", ">2.7 mA",
                         ">4.0 mA", ">6.5 mA", ">9.0 mA", ">12.5 mA"};

// Read one 4-byte block (EEPROM or configuration memory).
bool readBlock(uint16_t addr, uint8_t *buf) {
  Wire.beginTransmission(NTAG_ADDR);
  Wire.write(addr >> 8);
  Wire.write(addr & 0xFF);
  if (Wire.endTransmission() != 0) return false;
  if (Wire.requestFrom(NTAG_ADDR, (uint8_t)4) != 4) return false;
  for (uint8_t i = 0; i < 4; i++) buf[i] = Wire.read();
  return true;
}

// Read one byte of a session register (address + byte number inside it).
// If this fails on your board, try Wire.endTransmission(false) instead.
bool readRegister(uint16_t addr, uint8_t regByte, uint8_t &value) {
  Wire.beginTransmission(NTAG_ADDR);
  Wire.write(addr >> 8);
  Wire.write(addr & 0xFF);
  Wire.write(regByte);
  if (Wire.endTransmission() != 0) return false;
  if (Wire.requestFrom(NTAG_ADDR, (uint8_t)1) != 1) return false;
  value = Wire.read();
  return true;
}

void printEhConfig(const char *label, uint8_t cfg) {
  Serial.print(label);
  Serial.print(F(": 0x"));
  Serial.println(cfg, HEX);
  Serial.print(F("  Harvesting enabled : "));
  Serial.println((cfg & 0x01) ? F("yes") : F("no"));
  Serial.print(F("  Output voltage     : "));
  Serial.println(VOLTAGE[(cfg >> 1) & 0x03]);
  Serial.print(F("  Power check        : "));
  Serial.println((cfg & 0x08) ? F("disabled") : F("active"));
  Serial.print(F("  Minimum current    : "));
  Serial.println(CURRENT[(cfg >> 4) & 0x07]);
}

void setup() {
  Serial.begin(115200);
  while (!Serial) {}
  Wire.begin();

  Wire.beginTransmission(NTAG_ADDR);
  if (Wire.endTransmission() != 0) {
    Serial.println(F("No answer at 0x54. Check VCC, pull-ups and wiring."));
    return;
  }

  uint8_t block[4];
  if (readBlock(EH_CONFIG_BLOCK, block)) {
    printEhConfig("EH_CONFIG (boot setting, block 3Dh)", block[0]);
  } else {
    Serial.println(F("Could not read the configuration block."));
  }

  printLiveRegister();
}

// Session register EH_CONFIG_REG. Bit positions here are from memory of the
// datasheet (section 8.1.4.7): check them there before relying on them.
//   bit 7 EH_LOAD_OK : field is strong enough for the configured load
//   bit 3 EH_TRIGGER : harvesting output switched on
//   bit 0 EH_ENABLE  : harvesting enabled
void printLiveRegister() {
  uint8_t reg;
  if (!readRegister(EH_CONFIG_REG, 0, reg)) {
    Serial.println(F("Could not read the session register."));
    return;
  }
  Serial.print(F("EH_CONFIG_REG (live, A7h): 0x"));
  Serial.print(reg, HEX);
  Serial.print(F("  load ok="));
  Serial.print((reg >> 7) & 1);
  Serial.print(F("  trigger="));
  Serial.print((reg >> 3) & 1);
  Serial.print(F("  enable="));
  Serial.println(reg & 1);
}

// Hold a phone on the antenna while this runs to see if "load ok" turns 1.
void loop() {
  delay(2000);
  printLiveRegister();
}
