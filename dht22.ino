/*
arduino-cli compile --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc .
arduino-cli upload -p /dev/ttyACM0 --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc .
arduino-cli monitor -p /dev/ttyACM0 -c baudrate=115200
*/

#include "gpio.c"
#include "config.h"

#define GPIO_PIN 17

void print32Bits(uint32_t value) {
  for (int i = 31; i >= 0; i--) {
    Serial.print((value >> i) & 1);
    if (i % 4 == 0 && i > 0) {
      Serial.print(" ");
    }
  }
  Serial.println();
}


void setup() {
    Serial.begin(9600);
    delay(5000);
    // set_pin_read_enable(GPIO_PIN);
    // set_pin_pullup_resistor(GPIO_PIN);
    // gpio_test();
    Serial.println("Configuration complete. Starting to read pin state.");
    Serial.println("------------------------------------");
}

void loop() {
    uint32_t w_pin = 17;
    uint32_t r_pin = 18;

    delay(1000);
    write_pin(w_pin, 0);
    Serial.println(read_pin(r_pin));
    delay(1000);
    write_pin(w_pin, 1);
    Serial.println(read_pin(r_pin));
}
