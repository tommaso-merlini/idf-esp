#include "config.h"
#include <stdint.h>
#include <stdbool.h>
#include "Arduino.h"
#include "gpio.h"

bool waitForPinState(uint8_t pin, uint8_t state, uint16_t timeout_us);
uint32_t measurePulseDuration(uint8_t pin, uint8_t state, uint16_t timeout_us);
bool readDHT22(uint32_t pin, float *temperature, float *humidity);
