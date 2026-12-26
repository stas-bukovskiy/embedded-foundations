#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#define BLINK_GPIO GPIO_NUM_4

static const char *TAG = "blinky";

void app_main(void) {
    ESP_ERROR_CHECK(gpio_reset_pin(BLINK_GPIO));
    ESP_ERROR_CHECK(gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT));

    uint8_t level = 0; 
    while(1) {
        level ^= 1;
        gpio_set_level(BLINK_GPIO, level);
        ESP_LOGI(TAG, "GPIO%d = %d", BLINK_GPIO, level);

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}