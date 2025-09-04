#include <stdio.h>
#include "sx1278.h"
#include "port.h"
#include "esp_log.h"


void sx1278_transmit_task(void* pvParams){
    char* txBuf = "Hello World!!";
    while(1){
        SX1278_transmit((uint8_t*)txBuf, sizeof(txBuf));
        ESP_LOGI("Main", "Data sent: %s", txBuf);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
    vTaskDelete(NULL);
}

void sx1278_receive_task(void* pvParams){
    uint8_t rxBuf[MAX_DATA_LEN];
    while(1){
        SX1278_receive((sx1278_config_t*)pvParams, rxBuf);
        ESP_LOGI("Main", "Data received: %s", rxBuf);
        vTaskDelay(pdMS_TO_TICKS(10)); // Prevent watchdog timer
    }
    vTaskDelete(NULL);
}


void app_main(void)
{

    sx1278_config_t sx1278_config = {
        .sx1278_lr_mode = SX1278_LORA_MODE,
        .sx1278_frequency = SX1278_FREQ_433MHZ,
        .sx1278_rx_mode = SX1278_RXSINGLE_MODE
    };

    MCUResourceInit(); // Initialise SPI
    SX1278_config(&sx1278_config);// Initialise LoRa module

    xTaskCreate(sx1278_transmit_task, "Transmit task", 4096, NULL, 1, NULL);
    //xTaskCreate(sx1278_receive_task, "Receive task", 4096, &sx1278_config, 1, NULL);
}