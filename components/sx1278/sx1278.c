#include "sx1278.h"
#include "stdio.h"
#include "esp_log.h"

static const char* TAG = "SX1278";

/*Puts module in sleep mode*/
void SX1278_sleep_mode(){
    uint8_t tmpRegOpMode = ReadRegister(RegOpMode);
    tmpRegOpMode |= SX1278_SLEEP_MODE;
    WriteRegister(RegOpMode, tmpRegOpMode);
}

/*Puts module in standby mode*/
void SX1278_standby_mode(){
    uint8_t tmpRegOpMode = ReadRegister(RegOpMode);
    tmpRegOpMode |= SX1278_STBY_MODE;
    WriteRegister(RegOpMode, tmpRegOpMode);
}

/*Puts module in tx mode*/
void SX1278_tx_mode(){
    uint8_t tmpRegOpMode = ReadRegister(RegOpMode);
    tmpRegOpMode |= SX1278_TX_MODE;
    WriteRegister(RegOpMode, tmpRegOpMode);
}

/*Puts module in rx mode*/
void SX1278_rx_mode(uint8_t rxMode){
    uint8_t tmpRegOpMode = ReadRegister(RegOpMode);
    tmpRegOpMode |= rxMode;
    WriteRegister(RegOpMode, tmpRegOpMode);
}

/*Set the long range mode of the module*/
void SX1278_config_lr(uint8_t longRangeMode){
    //TODO: check if config values are valid
    uint8_t tmpRegOpMode = ReadRegister(RegOpMode);
    tmpRegOpMode |= longRangeMode << 7;
    WriteRegister(RegModemConfig1, tmpRegOpMode);
}

void SX1278_readID(){
    uint8_t siliconID = ReadRegister(RegVersion);
    ESP_LOGI(TAG, "Semtech silicon ID: %x", siliconID);
}

/*Set the power amplier of the module*/
void SX1278_config_pa(uint8_t paOutputPin){
    //TODO: check if config values are valid
    uint8_t tmpRegPaConfig = ReadRegister(RegPaConfig);
    tmpRegPaConfig |= paOutputPin << 7;
    WriteRegister(RegModemConfig1, tmpRegPaConfig);
}

/*Set the bandwidth of the module*/
void SX1278_config_bw(uint8_t bandwidth){
    //TODO: check if config values are valid
    uint8_t tmpRegConfig1 = ReadRegister(RegModemConfig1);
    tmpRegConfig1 |= bandwidth << 4;
    WriteRegister(RegModemConfig1, tmpRegConfig1);
}

/*Set the coding rate of the module*/
void SX1278_config_cr(uint8_t codingRate){
    //TODO: check if config values are valid
    uint8_t tmpRegConfig1 = ReadRegister(RegModemConfig1);
    tmpRegConfig1 |= codingRate << 1;
    WriteRegister(RegModemConfig1, tmpRegConfig1);
}

void SX1278_config_freq(uint32_t frequency){
    //TODO: check if config values are valid
    uint64_t rfFreq = (frequency << 19) / 32000000;
    uint8_t freqMSB = rfFreq >> 16;
    uint8_t freqMSBMid = rfFreq >> 8;
    uint8_t freqLSB = (uint8_t)rfFreq;
    WriteRegister(RegFrfMsb, freqMSB);
    WriteRegister(RegFrfMid, freqMSBMid);
    WriteRegister(RegFrfLsb, freqLSB);
}

/*Set the spreading factor of the module*/
void SX1278_config_sf(uint8_t spreadingFactor){
    //TODO: check if config values are valid
    uint8_t tmpRegConfig1 = ReadRegister(RegModemConfig1);
    uint8_t tmpRegConfig2 = ReadRegister(RegModemConfig2);
    uint8_t tmpRegDetectOpt = ReadRegister(RegDetectOptimize);
    tmpRegConfig2 |= spreadingFactor << 4;
    if(spreadingFactor == 6){
        tmpRegConfig1 |= 0x01;
        tmpRegDetectOpt |= 0x05;
        WriteRegister(RegModemConfig1, tmpRegConfig1);
        WriteRegister(RegDetectOptimize, tmpRegDetectOpt);
        WriteRegister(RegDetectionThreshold, 0x0C);
    }else{
        tmpRegConfig1 &= 0xfe;
        tmpRegDetectOpt |= 0x03;
        WriteRegister(RegModemConfig1, tmpRegConfig1);
        WriteRegister(RegDetectOptimize, tmpRegDetectOpt);
        WriteRegister(RegDetectionThreshold, 0x0A);
    }
    WriteRegister(RegModemConfig2, tmpRegConfig2);
}

/*Function that configures all the parameters of the module*/
void SX1278_config(sx1278_config_t *sx1278_config){
    SX1278_readID();
    SX1278_sleep_mode(); // module has to be in sleep mode to write to registers
    SX1278_config_sf(sx1278_config->sx1278_spreading_factor);
    SX1278_config_cr(sx1278_config->sx1278_coding_rate);
    SX1278_config_bw(sx1278_config->sx1278_bandwidth);
    SX1278_config_pa(sx1278_config->sx1278_pa_mode);
    SX1278_config_freq(sx1278_config->sx1278_frequency);
}

void SX1278_transmit(uint8_t *transmit_buffer, uint8_t size){
    SX1278_standby_mode();
    WriteRegister(RegFifoAddrPtr, RegFifoTxBaseAddr);
    for(uint8_t i = 0; i<size; i++){
        WriteRegister(RegFifo, transmit_buffer[i]);
    }
    WriteRegister(RegPayloadLength, size);
    SX1278_tx_mode();
    while((ReadRegister(RegIrqFlags) & TxDoneMask) == 0){
        vTaskDelay(pdMS_TO_TICKS(10)); // Prevent watchdog timer
    }
    WriteRegister(RegIrqFlags, TxDoneMask);
}

void SX1278_receive(sx1278_config_t *sx1278_config, uint8_t *receive_buffer){

    SX1278_standby_mode();
    if(sx1278_config->sx1278_rx_mode == SX1278_RXSINGLE_MODE){
        SX1278_rx_mode(SX1278_RXSINGLE_MODE);
        while((ReadRegister(RegIrqFlags) & RxDoneMask) == 0){
            if((ReadRegister(RegIrqFlags) & RxTimeoutMask) == RxTimeoutMask){
                ESP_LOGI(TAG, "Reception timed out. No data received");
                return;
            }
        }
        if((ReadRegister(RegIrqFlags) & PayloadCrcErrorMask) == PayloadCrcErrorMask){
            ESP_LOGI(TAG, "CRC Error in packet. Entering sleep mode");
            SX1278_sleep_mode();
        }
        else{
            WriteRegister(RegFifoAddrPtr, RegFifoRxBaseAddr);
            for(uint8_t i = 0; i<ReadRegister(RegRxNbBytes); i++){
                receive_buffer[i] = ReadRegister(RegFifo);
            }
        }
    }else{
        SX1278_rx_mode(SX1278_RXCONTINUOUS_MODE);
        while(1){
            while((ReadRegister(RegIrqFlags) & RxDoneMask) == 0){
                vTaskDelay(pdMS_TO_TICKS(10)); // Prevent watchdog timer
            }
            if((ReadRegister(RegIrqFlags) & PayloadCrcErrorMask) == PayloadCrcErrorMask){
                ESP_LOGI(TAG, "CRC Error in packet. Entering sleep mode");
            }
            else{
                WriteRegister(RegFifoAddrPtr, RegFifoRxBaseAddr);
                for(uint8_t i = 0; i<ReadRegister(RegRxNbBytes); i++){
                    receive_buffer[i] = ReadRegister(RegFifo);
                }
            }
        }
    }
}