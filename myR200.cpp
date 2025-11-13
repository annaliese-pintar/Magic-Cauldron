#include "myR200.h"

// Constructor
R200::R200() {
  tagPresent = false;
  memset(tagID, 0, 12);
}

// Initialize the reader
void R200::begin(HardwareSerial *ser, int baud, int rxPin, int txPin) {
  serial = ser;
  serial->begin(baud, SERIAL_8N1, rxPin, txPin);
  tagPresent = false;
  memset(tagID, 0, 12);
}

// Send poll command to reader
void R200::poll() {
  // Command frame: Header | Type | Command | ParamLen(2) | Checksum | End
  //                 0xAA  | 0x00 |  0x22   |   00 00     |   0x22   | 0xDD
  uint8_t cmd[] = {0xAA, 0x00, 0x22, 0x00, 0x00, 0x22, 0xDD};
  serial->write(cmd, 7);
}

// Read and process response from reader
void R200::update() {
  // Wait a moment for response to arrive
  delay(50);
  
  // Check if any data available
  if (serial->available() == 0) {
    return;
  }
  
  // Read all available bytes into buffer
  uint8_t pos = 0;
  memset(buffer, 0, 64);
  
  while (serial->available() && pos < 64) {
    buffer[pos] = serial->read();
    pos++;
    
    // Stop if we hit the end of frame marker (0xDD)
    if (buffer[pos-1] == 0xDD) {
      break;
    }
  }
  
  // Validate frame: must start with 0xAA and end with 0xDD
  if (pos < 2 || buffer[0] != 0xAA || buffer[pos-1] != 0xDD) {
    return;
  }
  
  // Check what type of response we got (byte 2 is the command)
  uint8_t command = buffer[2];
  
  if (command == 0x22) {
    // Single poll response - tag detected!
    // Tag ID (EPC) is 12 bytes starting at position 9
    // Frame: AA | 02 | 22 | 00 11 | C7 | 30 00 | [12-byte EPC] | CRC | DD
    //        0    1    2    3   4    5    6  7      9-20          21-22  23
    memcpy(tagID, &buffer[9], 12);
    tagPresent = true;
  }
  else if (command == 0xFF) {
    // Error response - no tag detected
    memset(tagID, 0, 12);
    tagPresent = false;
  }
}

// Print tag ID to Serial
void R200::printTag() {
  Serial.print("Tag: 0x");
  for (int i = 0; i < 12; i++) {
    if (tagID[i] < 0x10) {
      Serial.print("0");
    }
    Serial.print(tagID[i], HEX);
  }
  Serial.println();
}

