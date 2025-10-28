#include "../config.h"
#include <stdint.h>
#include <stdbool.h>
#include "gpio.h"

void write_pin(uint32_t pin, bool val)
{
    //TODO: check if pin in bound

    *GPIO_ENABLE_W1TS_REG |= (1u << pin);   // output enable
    if (val) {
        *GPIO_OUT_W1TS_REG |= (1u << pin);  // set
    } else {
        *GPIO_OUT_W1TC_REG |= (1u << pin);  // clear
    }
}

void set_pin_input(uint32_t pin) {
    //TODO: check if pin in bound
    *GPIO_ENABLE_W1TC_REG |= (1u << pin);   // output disable (clear bit)
}

uint32_t read_pin(uint32_t pin) {
    //TODO: check if pin in bound
    return (*GPIO_IN_REG >> pin) & 1u;
}
