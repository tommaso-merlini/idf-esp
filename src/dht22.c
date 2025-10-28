#include "../config.h"
#include <stdint.h>
#include <stdbool.h>
#include "Arduino.h"
#include "gpio.h"

// Wait for pin to change to expected state, with timeout
bool waitForPinState(uint8_t pin, uint8_t state, uint16_t timeout_us) {
  uint32_t start = micros();
  while (read_pin(pin) != state) {
    if (micros() - start > timeout_us) {
      return false; // Timeout
    }
  }
  return true;
}

// Measure how long the pin stays in a particular state
uint32_t measurePulseDuration(uint8_t pin, uint8_t state, uint16_t timeout_us) {
  uint32_t start = micros();
  while (read_pin(pin) == state) {
    if (micros() - start > timeout_us) {
      return 0; // Timeout
    }
  }
  return micros() - start;
}

bool readDHT22(uint32_t pin, float *temperature, float *humidity) {
  uint8_t data[5] = {0};
  
  // Step 1: Send start signal
  write_pin(pin, 0);      // Pull low
  delay(1);                     // Hold for 1ms
  write_pin(pin, 1);       // Pull high
  delayMicroseconds(20);        // Wait 20us
  set_pin_input(pin);      // Release bus
  
  // Step 2: Wait for sensor's response (pull low for 80us)
  if (!waitForPinState(pin, 0, 100)) {
    // Serial.println("Error: Sensor didn't respond (no low)");
    return false;
  }
  
  // Step 3: Wait for sensor to pull high (80us)
  if (!waitForPinState(pin, 1, 100)) {
    // Serial.println("Error: Sensor didn't pull high");
    return false;
  }
  
  // Step 4: Wait for sensor to pull low again (start of data)
  if (!waitForPinState(pin, 0, 100)) {
    // Serial.println("Error: Sensor didn't start data transmission");
    return false;
  }
  
  // Step 5: Read 40 bits (5 bytes)
  for (int i = 0; i < 5; i++) {
    data[i] = 0;
    for (int j = 7; j >= 0; j--) {
      // Wait for the 50us low before each bit
      if (!waitForPinState(pin, 1, 100)) {
        // Serial.println("Error: Timeout waiting for bit start (high)");
        return false;
      }
      
      // Measure the high pulse duration
      uint32_t duration = measurePulseDuration(pin, 1, 100);
      
      if (duration == 0) {
        // Serial.println("Error: Timeout measuring pulse duration");
        return false;
      }
      
      // If pulse > 40us, it's a '1', otherwise it's a '0'
      // 26-28us = '0', 70us = '1'
      if (duration > 40) {
        data[i] |= (1 << j);
      }
    }
  }
  
  // Step 6: Verify checksum
  uint8_t checksum = data[0] + data[1] + data[2] + data[3];
  if (checksum != data[4]) {
    // Serial.print("Error: Checksum mismatch! Expected: ");
    // Serial.print(checksum);
    // Serial.print(", Got: ");
    // Serial.println(data[4]);
    // Serial.print("Raw data: ");
    for (int i = 0; i < 5; i++) {
      // Serial.print(data[i], HEX);
      // Serial.print(" ");
    }
    // Serial.println();
    return false;
  }
  
  // Step 7: Calculate humidity and temperature
  // DHT22: 16-bit values (high byte and low byte)
  *humidity = ((data[0] << 8) | data[1]) * 0.1;
  
  // Temperature: check if negative (bit 15)
  int16_t temp_raw = (data[2] << 8) | data[3];
  if (temp_raw & 0x8000) {
    temp_raw &= 0x7FFF;  // Remove sign bit
    *temperature = (float)temp_raw * -0.1;
  } else {
    *temperature = (float)temp_raw * 0.1;
  }
  
  return true;
}


