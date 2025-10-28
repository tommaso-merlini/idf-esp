#pragma once
#include <stdint.h>
#include <stdbool.h>

void write_pin(uint32_t pin, bool val);
void set_pin_input(uint32_t pin);
uint32_t read_pin(uint32_t pin);
