#include <driver/gpio.h>
#include <esp_timer.h>
#include <esp_rom_sys.h>
#include <stdbool.h>
#include <stdint.h>

static bool waitForPinState(gpio_num_t pin, int state, uint32_t timeout_us) {
    uint64_t start = esp_timer_get_time();
    while (gpio_get_level(pin) != state) {
        if (esp_timer_get_time() - start > timeout_us) {
            return false;
        }
    }
    return true;
}

static uint32_t measurePulseDuration(gpio_num_t pin, int state, uint32_t timeout_us) {
    uint64_t start = esp_timer_get_time();
    while (gpio_get_level(pin) == state) {
        if (esp_timer_get_time() - start > timeout_us) {
            return 0;
        }
    }
    return (uint32_t)(esp_timer_get_time() - start);
}

bool readDHT22(gpio_num_t pin, float *temperature, float *humidity) {
    uint8_t data[5] = {0};

    gpio_set_direction(pin, GPIO_MODE_OUTPUT);

    // send start signal
    gpio_set_level(pin, 0);
    esp_rom_delay_us(1000);
    gpio_set_level(pin, 1);
    esp_rom_delay_us(20);

    gpio_set_pull_mode(pin, GPIO_PULLUP_ONLY);
    gpio_set_direction(pin, GPIO_MODE_INPUT);

    // wait for dht ok signal
    if (!waitForPinState(pin, 0, 100)) {
        return false;
    }
    if (!waitForPinState(pin, 1, 100)) {
        return false;
    }
    if (!waitForPinState(pin, 0, 100)) {
        return false;
    }

    // read 40 bits (5 bytes)
    for (int i = 0; i < 5; i++) {
        data[i] = 0;
        for (int j = 7; j >= 0; j--) {
            if (!waitForPinState(pin, 1, 100)) {
                return false;
            }

            uint32_t duration = measurePulseDuration(pin, 1, 100);

            if (duration == 0) {
                return false;
            }

            // if pulse > 40us, it's a '1', otherwise '0'
            if (duration > 40) {
                data[i] |= (1 << j);
            }
        }
    }

    // verify checksum
    uint8_t checksum = data[0] + data[1] + data[2] + data[3];
    if (checksum != data[4]) {
        return false;
    }

    // calculate humidity and temperature
    *humidity = ((data[0] << 8) | data[1]) * 0.1f;

    // temperature: check if negative (bit 15 set)
    int16_t temp_raw = (data[2] << 8) | data[3];
    if (temp_raw & 0x8000) {
        temp_raw = -(temp_raw & 0x7FFF);
    }
    *temperature = temp_raw * 0.1f;

    return true;
}
