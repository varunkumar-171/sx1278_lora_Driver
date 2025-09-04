#include "crc.h"

/*
    crc  previous CRC value
    data new data to be added to the CRC
    polynomial CRC polynomial selection
*/
uint16_t computeCRC(uint16_t crc, uint8_t data, uint16_t polynomial){
    uint8_t i;
    for(i = 0; i<8; i++){
        if( (((crc&0x8000) >> 8) ^ (data&0x80)) != 0){
            crc <<= 1;
            crc ^= polynomial;
        }
        else{
            crc <<= 1;
        }
        data <<=1;
    }
    return crc;
}

uint16_t radioPacketComputeCRC(uint8_t* buffer, uint8_t bufferLength, uint8_t crcType){
    uint8_t i;
    uint16_t crc;
    uint16_t polynomial;

    polynomial = (crcType == CRC_TYPE_IBM) ? CRC_TYPE_IBM : CRC_TYPE_CCITT;
    crc = (crcType == CRC_TYPE_IBM) ? CRC_IBM_SEED : CRC_CCITT_SEED;

    for(i = 0; i<bufferLength; i++){
        crc = computeCRC(crc, buffer[i], polynomial);
    }

    if(crcType == CRC_TYPE_IBM){
        return crc;
    }
    else{
        return (uint16_t)(~crc);
    }
}