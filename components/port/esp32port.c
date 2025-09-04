#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "esp_log.h"
#include "port.h"

const char *TAG = "PORT";
spi_device_handle_t spi;

uint8_t ReadRegister(uint8_t addr)
{
  esp_err_t ret;
  spi_transaction_t t;
  uint8_t tx_buffer[2] = {addr, 0x00};// wnr bit for write access, dummy byte so the data is received from miso
  uint8_t rx_buffer[2];
  memset(&t, 0, sizeof(t)); 
  t.length = 8 * sizeof(tx_buffer);  
  t.tx_buffer = tx_buffer; // wnr bit 0x00 for read access
  t.rx_buffer = rx_buffer;
  //xSemaphoreTake(spi_mutex, portMAX_DELAY);
  ret = spi_device_polling_transmit(spi, &t); // Blocking transmit
  ESP_ERROR_CHECK(ret);
  //xSemaphoreGive(spi_mutex);
  return rx_buffer[1];
}

void WriteRegister(uint8_t addr, uint8_t data)
{
  esp_err_t ret;
  spi_transaction_t t;
  uint8_t tx_buffer[2] = {(0x80 | addr), data};// wnr bit for write access
  memset(&t, 0, sizeof(t));
  t.length = 8 * sizeof(tx_buffer);      
  t.tx_buffer = tx_buffer;
  //xSemaphoreTake(spi_mutex, portMAX_DELAY); 
  ret = spi_device_polling_transmit(spi, &t); // Blocking transmit
  ESP_ERROR_CHECK(ret);
  //xSemaphoreGive(spi_mutex);
}

void sx1278_reset(){
  gpio_set_level(PIN_NUM_RST, 0);
  vTaskDelay(pdMS_TO_TICKS(10));
  gpio_set_level(PIN_NUM_RST, 1);
  vTaskDelay(pdMS_TO_TICKS(10));
}

uint32_t MCUResourceInit()
{
   gpio_reset_pin(PIN_NUM_RST);
   gpio_set_direction(PIN_NUM_RST, GPIO_MODE_OUTPUT);

  esp_err_t ret;
	/* SPI resource configuration */
  spi_bus_config_t buscfg = {
        .miso_io_num = PIN_NUM_MISO,
        .mosi_io_num = PIN_NUM_MOSI,
        .sclk_io_num = PIN_NUM_CLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1
  };
	spi_device_interface_config_t devcfg = {
        .clock_speed_hz = 10 * 1000 * 1000,     //Clock out at 10 MHz
        .mode = 0,                              //SPI mode 0
        .spics_io_num = PIN_NUM_CS,             //CS pin
        .queue_size = 7
        
  };
  ret = spi_bus_initialize(SPI_BUS, &buscfg, SPI_DMA_CH_AUTO);
  ESP_ERROR_CHECK(ret);
  ret = spi_bus_add_device(SPI_BUS, &devcfg, &spi);
  ESP_ERROR_CHECK(ret);

  sx1278_reset();

  return 0;
}
