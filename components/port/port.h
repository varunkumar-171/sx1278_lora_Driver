#ifndef __PORT_H__
#define __PORT_H__

#include "driver/spi_master.h"
#include "driver/gpio.h"
#include <stdlib.h>

#define SPI_BUS  SPI3_HOST
#define MAX_DATA_LEN 256

/* Definition for ESP32 Pins */
#define PIN_NUM_MISO GPIO_NUM_19
#define PIN_NUM_MOSI GPIO_NUM_23
#define PIN_NUM_CLK  GPIO_NUM_18
#define PIN_NUM_CS   GPIO_NUM_5
#define PIN_NUM_DIO0 GPIO_NUM_2
#define PIN_NUM_RST  GPIO_NUM_14

/*Function that sends and receives bytes via SPI*/
uint8_t ReadRegister(uint8_t addr);
void WriteRegister(uint8_t addr, uint8_t data);

/*Initializes the SPI bus and device*/
uint32_t MCUResourceInit();

/*Reset SX1278*/
void sx1278_reset();

#endif /*__PORT_H__*/