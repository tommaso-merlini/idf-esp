#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "dht22.h"

void app_main(void)
{
    gpio_num_t dht_pin = GPIO_NUM_17;

    printf("DHT22 ESP-IDF Test — Starting...\n");

    while (1) {
        float temp, hum;
        if (readDHT22(dht_pin, &temp, &hum)) {
            printf("DHT22: %.1f°C  |  %.1f%%\n", temp, hum);
        } else {
            printf("DHT22: Read failed\n");
        }
        vTaskDelay(pdMS_TO_TICKS(2100));
    }
}
