/*
 * R200 Tag Detection Example
 * Detects when tags arrive and are removed
 */

#include "myR200.h"

R200 rfid;
uint8_t lastTagID[12] = {0};
bool hadTag = false;

void setup() {
  Serial.begin(115200);
  rfid.begin(&Serial2, 115200, 44, 43);
  
  Serial.println("RFID Reader Ready!");
  Serial.println("Waiting for tags...\n");
}

void loop() {
  rfid.poll();
  rfid.update();
  
  // Tag detected?
  if (rfid.tagPresent) {
    
    // Is this a NEW tag (different from last one)?
    if (memcmp(rfid.tagID, lastTagID, 12) != 0) {
      Serial.println(">>> NEW TAG DETECTED <<<");
      rfid.printTag();
      Serial.println();
      
      // Remember this tag
      memcpy(lastTagID, rfid.tagID, 12);
      hadTag = true;
    }
    // else: same tag still present, don't print again
  }
  else {
    // No tag detected
    
    // Was there a tag before?
    if (hadTag) {
      Serial.println(">>> TAG REMOVED <<<");
      Serial.print("Was: 0x");
      for (int i = 0; i < 12; i++) {
        if (lastTagID[i] < 0x10) Serial.print("0");
        Serial.print(lastTagID[i], HEX);
      }
      Serial.println("\n");
      
      // Clear the last tag
      memset(lastTagID, 0, 12);
      hadTag = false;
    }
  }
  
  // Check twice per second
  delay(500);
}
