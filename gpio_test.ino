/*  gpio_selftest.ino  – ESP32-S3, Arduino core
    Wire GPIO-7  ───┐
                   ├─── GPIO-8   (jumper)
    GND  ──────────┘   (optional, for pull-up test)
*/

#include "config.h"          // your register definitions
#include <Arduino.h>

#define OUT_PIN  7
#define IN_PIN   8

void gpio_test() {
  Serial.println("\n=== GPIO self-test (automated) ===");
  Serial.println("Jumper: GPIO-7 to GPIO-8");

  // set_pin_output_enable(OUT_PIN);
  // set_pin_read_enable(IN_PIN);
  // set_pin_pullup_resistor(IN_PIN);

  // Test low
  write_pin(OUT_PIN, 0);
  bool test1 = (read_pin(IN_PIN) == 0);
  Serial.printf("LOW  : %s\n", test1 ? "PASS" : "FAIL");

  // Test high
  write_pin(OUT_PIN, 1);
  bool test2 = (read_pin(IN_PIN) == 1);
  Serial.printf("HIGH : %s\n", test2 ? "PASS" : "FAIL");

  // Speed test
  unsigned long start = micros();
  for (int i = 0; i < 1000; i++) {
    write_pin(OUT_PIN, i & 1);
  }
  unsigned long elapsed = micros() - start;
  Serial.printf("Speed: %.2f µs/write\n", elapsed / 1000.0);

  Serial.printf("\nResult: %s\n", (test1 && test2) ? "✓ PASS" : "✗ FAIL");
}

