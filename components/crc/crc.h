#ifndef __CRC_H__
#define __CRC_H__

#include <stdlib.h>
#include <stdint.h>

// CRC Types
#define CRC_TYPE_CCITT 0
#define CRC_TYPE_IBM 1

// Polynomial x^16 + x^12 + x^5 + 1
#define POLYNOMIAL_CCITT 0x1021
//Polynomial x^16 + x^15 + x^2 + 1
#define POLYNOMIAL_IBM 0x8005

//Seeds
#define CRC_CCITT_SEED 0x1D0F
#define CRC_IBM_SEED 0xFFFF

/*Compute CRC*/
uint16_t computeCRC(uint16_t crc, uint8_t data, uint16_t polynomial);

/*CRC computation for the packet*/
uint16_t radioPacketComputeCRC(uint8_t* buffer, uint8_t bufferLength, uint8_t crcType);

#endif