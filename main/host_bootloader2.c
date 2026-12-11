

#include <stdio.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"
#include "esp_err.h"
#include "esp_check.h"

#include "driver/uart.h"
#include "driver/gpio.h"

#include "esp32_port.h"
#include "esp_loader.h"



#define TAG "HOST_FLASHER"

#include <stdint.h>

extern const uint8_t hello_world_bin_start[]
    asm("_binary_hello_world_bin_start");

extern const uint8_t hello_world_bin_end[]
    asm("_binary_hello_world_bin_end");
#define HELLO_WORLD_BIN_SIZE \
    (hello_world_bin_end - hello_world_bin_start)

#define FLASH_OFFSET  0x10000
#define BLOCK_SIZE    4096

void app_main(void)
{
    esp_loader_t loader;

    esp32_port_t port = {
        .port.ops    = &esp32_uart_ops,
        .baud_rate   = 115200,
        .uart_port   = UART_NUM_2,
        .uart_rx_pin = GPIO_NUM_16,
        .uart_tx_pin = GPIO_NUM_17,
        .reset_pin   = GPIO_NUM_25,
        .boot_pin    = GPIO_NUM_26,
    };

    ESP_LOGI(TAG, "Initializing flasher...");

    ESP_ERROR_CHECK(esp_loader_init_serial(&loader, &port.port));

    ESP_LOGW(TAG, "Put target into download mode now.");
    ESP_LOGW(TAG, "Hold BOOT, press and release EN, then release BOOT.");

    vTaskDelay(pdMS_TO_TICKS(10000));
esp_loader_connect_args_t connect_args = ESP_LOADER_CONNECT_DEFAULT();

if (esp_loader_connect(&loader, &connect_args) != ESP_LOADER_SUCCESS) {
    ESP_LOGE(TAG, "Target connection failed.");
    return;
}

    ESP_LOGI(TAG, "Target connected.");

    esp_loader_flash_cfg_t cfg = {
        .offset = FLASH_OFFSET,
        .image_size = HELLO_WORLD_BIN_SIZE,
        .block_size = BLOCK_SIZE,
        .skip_verify = false,
    };

    esp_loader_error_t err = esp_loader_flash_start(&loader, &cfg);

    if (err != ESP_LOADER_SUCCESS) {
        ESP_LOGE(TAG, "Flash start failed: %d", err);
        return;
    }

    const uint8_t *image = hello_world_bin_start;
    uint32_t written = 0;

    while (written < HELLO_WORLD_BIN_SIZE) {
        uint32_t chunk = HELLO_WORLD_BIN_SIZE - written;

        if (chunk > BLOCK_SIZE) {
            chunk = BLOCK_SIZE;
        }

        err = esp_loader_flash_write(&loader, &cfg, image + written, chunk);

        if (err != ESP_LOADER_SUCCESS) {
            ESP_LOGE(TAG, "Flash write failed at %lu: %d",
                     (unsigned long)written, err);
            return;
        }

        written += chunk;

        ESP_LOGI(TAG, "Written: %lu / %lu bytes",
                 (unsigned long)written,
                 (unsigned long)HELLO_WORLD_BIN_SIZE);
    }

    err = esp_loader_flash_finish(&loader, &cfg);

    if (err != ESP_LOADER_SUCCESS) {
        ESP_LOGE(TAG, "Flash verification/finish failed: %d", err);
        return;
    }

    ESP_LOGI(TAG, "Firmware flashed and verified successfully.");

    esp_loader_reset_target(&loader);
}
