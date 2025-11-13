/*
 * Simple R200 RFID Reader Library
 * Header File
 */

#ifndef R200_SIMPLE_H
#define R200_SIMPLE_H

#include <Arduino.h>

class R200 {
  private:
    HardwareSerial *serial;
    uint8_t buffer[64];
    
  public:
    uint8_t tagID[12];      // Current tag ID (12 bytes)
    bool tagPresent;        // Is a tag currently detected?
    
    // Constructor
    R200();
    
    // Initialize the reader
    void begin(HardwareSerial *ser, int baud, int rxPin, int txPin);
    
    // Send poll command to check for tags
    void poll();
    
    // Read and process response from reader
    void update();
    
    // Print current tag ID to Serial
    void printTag();
};

#endif