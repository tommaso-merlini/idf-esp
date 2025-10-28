/*
arduino-cli compile --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc .
arduino-cli upload -p /dev/ttyACM0 --fqbn esp32:esp32:esp32s3:CDCOnBoot=cdc .
arduino-cli monitor -p /dev/ttyACM0 -c baudrate=115200
*/

#include "src/dht22.h"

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
    Serial.println("DHT22 Sensor Reader");
    Serial.println("Configuration complete. Starting to read sensor.");
    Serial.println("------------------------------------");
    
    delay(2000); // DHT22 needs time to stabilize after power-on
}

void loop() {
    float temperature, humidity;
    
    if (readDHT22(GPIO_PIN, &temperature, &humidity)) {
      Serial.println("=== SUCCESS ===");
      Serial.print("Humidity: ");
      Serial.print(humidity, 1);
      Serial.println(" %");
      
      Serial.print("Temperature: ");
      Serial.print(temperature, 1);
      Serial.println(" °C");
      Serial.println();
    } else {
      Serial.println("Failed to read from DHT22 sensor");
      Serial.println();
    }
    
    delay(2000); // Wait at least 2 seconds between readings
}
