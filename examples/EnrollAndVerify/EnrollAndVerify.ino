/*
  Adafruit Fingerprint Sensor Enroll + Verify + EEPROM Example
  Author: VED SHRIHARSH PRABHUDESAI
  Email: vedsprabhudesaimy@outlook.com
  Date: May 2026

  This example demonstrates how to connect, enroll, verify, and
  persist fingerprint IDs using EEPROM on the Arduino UNO R4 WiFi.

  Wiring:
    VCC -> 5V
    GND -> GND
    TX  -> RX1 (pin 0)
    RX  -> TX1 (pin 1)

  Functionality:
    - Initializes the sensor
    - Allows enrollment of new fingerprints with an ID
    - Saves enrolled IDs into EEPROM
    - Continuously scans for fingerprints and prints matched ID + confidence

  Libraries Required:
    Adafruit Fingerprint Sensor Library
    EEPROM (built-in)
*/

#include <Adafruit_Fingerprint.h>
#include <EEPROM.h>

Adafruit_Fingerprint finger = Adafruit_Fingerprint(&Serial1);

uint8_t id;

void setup() {
  Serial.begin(9600);
  Serial.println("UNO R4 WiFi Fingerprint Enroll + Verify + EEPROM");

  Serial1.begin(57600);

  if (finger.verifyPassword()) {
    Serial.println("✅ Fingerprint sensor detected!");
  } else {
    Serial.println("❌ Did not find fingerprint sensor.");
    while (1) { delay(1); }
  }

  Serial.println("Type 'E' to enroll or 'V' to verify");
}

void loop() {
  if (Serial.available()) {
    char cmd = Serial.read();
    if (cmd == 'E') {
      Serial.println("Enter ID number (1-127):");
      id = readNumber();
      if (id == 0) return;
      enrollFingerprint(id);
    } else if (cmd == 'V') {
      getFingerprintID();
    }
  }
}

uint8_t readNumber(void) {
  uint8_t num = 0;
  while (num == 0) {
    while (!Serial.available());
    num = Serial.parseInt();
  }
  return num;
}

void enrollFingerprint(uint8_t id) {
  int p = -1;
  Serial.print("Enrolling ID #");
  Serial.println(id);

  Serial.println("Place finger on sensor...");
  while (p != FINGERPRINT_OK) {
    p = finger.getImage();
  }
  p = finger.image2Tz(1);
  if (p != FINGERPRINT_OK) { Serial.println("Error"); return; }

  Serial.println("Remove finger");
  delay(2000);
  while (finger.getImage() != FINGERPRINT_NOFINGER);

  Serial.println("Place same finger again...");
  while ((p = finger.getImage()) != FINGERPRINT_OK);
  p = finger.image2Tz(2);
  if (p != FINGERPRINT_OK) { Serial.println("Error"); return; }

  p = finger.createModel();
  if (p != FINGERPRINT_OK) { Serial.println("Error"); return; }

  p = finger.storeModel(id);
  if (p == FINGERPRINT_OK) {
    Serial.println("✅ Fingerprint enrolled successfully!");
    EEPROM.update(id, 1); // mark ID as enrolled
    Serial.print("Saved ID #");
    Serial.print(id);
    Serial.println(" in EEPROM");
  } else {
    Serial.println("❌ Error storing fingerprint");
  }
}

int getFingerprintID() {
  uint8_t p = finger.getImage();
  if (p != FINGERPRINT_OK) return -1;

  p = finger.image2Tz();
  if (p != FINGERPRINT_OK) return -1;

  p = finger.fingerFastSearch();
  if (p != FINGERPRINT_OK) {
    Serial.println("No match found");
    return -1;
  }

  if (EEPROM.read(finger.fingerID) == 1) {
    Serial.print("Matched ID #");
    Serial.print(finger.fingerID);
    Serial.print(" with confidence ");
    Serial.println(finger.confidence);
  } else {
    Serial.print("Fingerprint matched ID #");
    Serial.print(finger.fingerID);
    Serial.println(" but EEPROM does not mark it as enrolled");
  }
  return finger.fingerID;
}
