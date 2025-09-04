#ifndef __SX1278_H__
#define __SX1278_H__

#include "port.h"

/* ----------------------------------------------------------------------------- *\
SX1278 header library that only defines the LoRa configuration Mode
\* ----------------------------------------------------------------------------- */

#define RegFifo 0x00        /*FIFO read/write access */
//Common Register Settings
#define RegOpMode 0x01      /*Operating mode & LoRa / FSK selection*/
#define RegFrfMsb 0x06      /*RF Carrier Frequency, Most Significant Bits*/
#define RegFrfMid 0x07      /*RF Carrier Frequency, Intermediate Bits*/
#define RegFrfLsb 0x08      /*RF Carrier Frequency, Least Significant Bits*/
//Registers for RF blocks
#define RegPaConfig 0x09    /*PA selection and Output Power control*/
#define RegPaRamp 0x0A      /*Control of PA ramp time, low phase noise PLL*/
#define RegOcp 0x0B         /*Over Current Protection control*/
#define RegLna 0x0C         /*LNA settings*/
//LoRa page registers
#define RegFifoAddrPtr 0x0D /*FIFO SPI pointer*/
#define RegFifoTxBaseAddr 0x0E /*Start Tx data*/
#define RegFifoRxBaseAddr 0x0F /*Start Rx data*/
#define FifoRxCurrentAddr 0x10 /*Start address of lastpacket received*/
#define RegIrqFlagsMask 0x11 /*Optional IRQ flag mask*/
#define RegIrqFlags 0x12    /*IRQ flags*/
#define RegRxNbBytes 0x13   /*Number of received bytes*/
#define RegRxHeaderCntValueMsb 0x14 /*Number of valid headersreceived*/
#define RegRxHeaderCntValueLsb 0x15 /*Number of valid headersreceived*/
#define RegRxPacketCntValueMsb 0x16 /*Number of valid packetsreceived*/
#define RegRxPacketCntValueLsb 0x17 /*Number of valid packetsreceived*/
#define RegModemStat 0x18   /*Live LoRa modem status*/
#define RegPktSnrValue 0x19 /*Estimation of last packetSNR*/
#define RegPktRssiValue 0x1A /*RSSI of last packet*/
#define RegRssiValue 0x1B   /*Current RSSI*/
#define RegHopChannel 0x1C  /*FHSS start channel*/
#define RegModemConfig1 0x1D /*Modem PHY config 1*/
#define RegModemConfig2 0x1E /*Modem PHY config 2*/
#define RegSymbTimeoutLsb 0x1F /*Receiver timeout value*/
#define RegPreambleMsb 0x20 /*Size of preamble*/
#define RegPreambleLsb 0x21 /*Size of preamble*/
#define RegPayloadLength 0x22 /*LoRa payload length*/
#define RegMaxPayloadLength 0x23 /*LoRa maximum payload length*/
#define RegHopPeriod 0x24   /*FHSS Hop period*/
#define RegFifoRxByteAddr 0x25 /*Address of last byte written in FIFO*/
#define RegModemConfig3 0x26 /*Modem PHY config 3*/
#define RegFeiMsb 0x28 /*Estimated frequency error*/
#define RegFeiMid 0x29 /*Estimated frequency error*/
#define RegFeiLsb 0x2A /*Estimated frequency error*/
#define RegRssiWideband 0x2C /*Wideband RSSI measurement*/
#define RegIfFreq1 0x2F /*Optimize receiver*/
#define RegIfFreq2 0x30 /*Optimize receiver*/
#define RegDetectOptimize 0x31 /*LoRa detection Optimize for SF6*/
#define RegInvertIQ 0x33 /*Invert LoRa I and Q signals*/
#define RegHighBwOptimize1 0x36 /*Sensitivity optimisation for 500 kHz bandwidth*/
#define RegDetectionThreshold 0x37 /*LoRa detection threshold for SF6*/
#define RegSyncWord 0x39    /*LoRa Sync Word*/
#define RegHighBwOptimize2 0x3A /*Sensitivity optimisation for 500 kHz bandwidth*/
#define RegInvertIQ2 0x3B /*Optimize for inverted IQ*/
// IO control registers
#define RegDioMapping1 0x40 /*Mapping of pins DIO0 to DIO3*/
#define RegDioMapping2 0x41 /*Mapping of pins DIO4 and DIO5, ClkOut frequency*/
// Version register
#define RegVersion 0x42 /*Semtech ID relating the silicon revision*/
// Additional Registers
#define RegTcxo 0x4B /*TCXO or XTAL input setting*/
#define RegPaDac 0x4D /*Higher power settings of the PA*/
#define RegFormerTemp 0x5B /*Stored temperature during the former IQ Calibration*/
#define RegAgcRef 0x61 /*Adjustment of the AGC thresholds*/
#define RegAgcThresh1 0x62 /*Adjustment of the AGC thresholds*/
#define RegAgcThresh2 0x63 /*Adjustment of the AGC thresholds*/
#define RegAgcThresh3 0x64 /*Adjustment of the AGC thresholds*/
#define RegPll 0x70     /*Control of the PLL bandwidth*/
#define RegTest 0x71        /*Internal test registers. Do not overwrite*/

/*Device modes*/
#define SX1278_SLEEP_MODE 0x00
#define SX1278_STBY_MODE 0x01
#define SX1278_FSTX_MODE 0x02
#define SX1278_TX_MODE 0x03
#define SX1278_FSRX_MODE 0x04
#define SX1278_RXCONTINUOUS_MODE 0x05
#define SX1278_RXSINGLE_MODE 0x06
#define SX1278_CAD_MODE 0x07


/*Long Range Modes*/
typedef enum{
    SX1278_FSK_OOK_MODE = 0,
    SX1278_LORA_MODE = 1
}sx1278_lr_mode_t;

/*Power Amplifier Configuration*/
#define RFO_PIN 0x00
#define PA_BOOST_PIN 0x80
#define MAX_POWER 0x70

typedef enum{
    SX1278_POWER_2_DBM = 0,
    SX1278_POWER_4_DBM = 2,
    SX1278_POWER_8_DBM = 6,
    SX1278_POWER_11_DBM = 9,
    SX1278_POWER_14_DBM = 12,
    SX1278_POWER_17_DBM = 15
}sx1278_pa_mode_t;

/*Signal Bandwidth*/
typedef enum{
    SX1278_BW_7_8KHZ = 0,
    SX1278_BW_10_4KHZ = 1,
    SX1278_BW_15_6KHZ = 2,
    SX1278_BW_20_8KHZ = 3,
    SX1278_BW_31_25KHZ = 4,
    SX1278_BW_41_7KHZ = 5,
    SX1278_BW_62_5KHZ = 6,
    SX1278_BW_125KHZ = 7,
    SX1278_BW_250KHZ = 8,
    SX1278_BW_500KHZ = 9
}sx1278_bandwidth_t;

/*Module frequency*/
typedef enum{
    SX1278_FREQ_169MHZ = 0,
    SX1278_FREQ_433MHZ = 1,
    SX1278_FREQ_470MHZ = 2,
    SX1278_FREQ_866MHZ = 3,
    SX1278_FREQ_915MHZ = 4,
}sx1278_frequency_t;

/*Coding Rate*/
typedef enum{
    SX1278_CR_4_5 = 1,
    SX1278_CR_4_6 = 2,
    SX1278_CR_4_7 = 3,
    SX1278_CR_4_8 = 4
}sx1278_coding_rate_t;

/*Spreading Factor*/
typedef enum{
    SX1278_SF_64 = 6,
    SX1278_SF_128 = 7,
    SX1278_SF_256 = 8,
    SX1278_SF_512 = 9,
    SX1278_SF_1024 = 10,
    SX1278_SF_2048 = 11,
    SX1278_SF_4096 = 12
}sx1278_spreading_factor_t;


typedef struct{
    sx1278_lr_mode_t sx1278_lr_mode;
    sx1278_frequency_t sx1278_frequency; // frequency in Hz
    sx1278_pa_mode_t sx1278_pa_mode;
    sx1278_bandwidth_t sx1278_bandwidth;
    sx1278_coding_rate_t sx1278_coding_rate;
    sx1278_spreading_factor_t sx1278_spreading_factor;
    uint8_t sx1278_rx_mode; // use the rx device mode macros
}sx1278_config_t;

/*SX1278 modem status values*/
typedef enum{
    SX1278_SIGNAL_DETECTED,
    SX1278_SIGNAL_SYNCED,
    SX1278_RX_ONGOING,
    SX1278_VALID_HEADER,
    SX1278_MODEM_CLEAR
}sx1278_modem_status_t;

typedef struct{
    uint8_t sx1278_mode;
    sx1278_modem_status_t sx1278_modem_status;
    uint8_t packetRSSI;
    uint8_t packetSNR;
    uint8_t crc;
    uint8_t signalBandwidth;
    uint8_t codingRate;
    uint8_t spreadingFactor;
}sx1278_link_status_t;

/*IRQ Masks*/
#define CadDetectedMask 0x00
#define FhssChangeChannelMask 0x02
#define CadDoneMask 0x04
#define TxDoneMask 0x08
#define ValidHeaderMask 0x10
#define PayloadCrcErrorMask 0x20
#define RxDoneMask 0x40
#define RxTimeoutMask 0x80


/*Set SX1278 to sleep mode*/
void SX1278_sleep_mode();

/*Set SX1278 to standby mode*/
void SX1278_standby_mode();

/*Set SX1278 to receive mode*/
void SX1278_rx_mode(uint8_t rxMode);

/*Set SX1278 to transmit mode*/
void SX1278_tx_mode();

/*Set all the configured parameters of the module*/
void SX1278_config(sx1278_config_t *sx1278_config);

/*Set the long range mode of the module*/
void SX1278_config_lr(uint8_t longRangeMode);

/*Set the frequency of the module*/
void SX1278_config_freq(uint32_t frequency);

/*Set the power amplifier of the module*/
void SX1278_config_pa(uint8_t paOutputPin);

/*Set the bandwidth of the module*/
void SX1278_config_bw(uint8_t bandwidth);

/*Set the coding rate of the module*/
void SX1278_config_cr(uint8_t codingRate);

/*Set the spreading factor of the module*/
void SX1278_config_sf(uint8_t spreadingFactor);

/*Read the silicon ID of the module*/
void SX1278_readID();

/*Transmit Data*/
void SX1278_transmit(uint8_t *transmit_buffer, uint8_t size);

/*Receive Data*/
void SX1278_receive(sx1278_config_t *sx1278_config, uint8_t *receive_buffer);


#endif /* __SX1278_H__ */