#include "config.h"
#include <stdint.h>
#include <stdbool.h>

volatile uint32_t* getIOMuxPinRegAddress(uint32_t pin) {
    return (volatile uint32_t *)(IO_MUX_BASE_ADD + 0x10 + (4 * pin));
}

// void set_pin_output_enable(uint32_t pin) {
//     //TODO: check if pin in bound
//     volatile uint32_t* GPIOOutputModesRegAddress = (volatile uint32_t *)(GPIO_BASE_ADD + 0x0554 + (4 * pin));
//     *GPIOOutputModesRegAddress |= (0x100 << (GPIO_FUNC_OUT_SEL - 1));
// }

void write_pin(uint32_t pin, bool val)
{
    //TODO: check if pin in bound

    *GPIO_ENABLE_W1TS_REG |= (1u << pin);   // output enable

    if (val)
        *GPIO_OUT_W1TS_REG |= (1u << pin);  // set
    else
        *GPIO_OUT_W1TC_REG |= (1u << pin);  // clear
}

//WARNING: i dont know if these work, cause the read pin function works even without these 2... maybe arduino is doing it for me?
// void set_pin_read_enable(uint32_t pin) {
//     //TODO: check if pin in bound
//     volatile uint32_t* IOMuxPinRegAddress = getIOMuxPinRegAddress(pin);
//     *IOMuxPinRegAddress |= (1u << (IO_MUX_FUN_IE));
// }
//
// void set_pin_pullup_resistor(uint32_t pin) {
//     //TODO: check if pin in bound
//     volatile uint32_t* IOMuxPinRegAddress = getIOMuxPinRegAddress(pin);
//     *IOMuxPinRegAddress |= (1u << (IO_MUX_MCU_WPU));
// }

uint32_t read_pin(uint32_t pin) {
    //TODO: check if pin in bound
    return (*GPIO_IN_REG >> pin) & 1u;
}
