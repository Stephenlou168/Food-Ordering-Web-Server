#ifndef PIN_MAPPING_H
#define PIN_MAPPING_H

// ETHERNET interface
#define ETH_RMII_TX_EN  21
#define ETH_RMII_TXD0   19
#define ETH_RMII_TXD1   22
#define ETH_RMII_RXD0   25
#define ETH_RMII_RXD1   26
#define ETH_RMII_CRS_DV 27
#define ETH_RMII_REFCLK 0
#define ETH_RMII_MDC    23
#define ETH_RMII_MDIO   18
#define ETH_RMII_RESET  5
#define ETH_DEFAUL_ADD 1

//LTE interface
#define LTE_RX      12
#define LTE_TX      14
#define LTE_PWR     32
#define LTE_RESET   33
#define LTE_SIM_SEL 13

//UART interface
#define UART_NUM        UART_NUM_1
#define TXD_PIN         10
#define RXD_PIN         9

//SD card interface
#define SD_SPI_CDT  36
#define SD_SPI_CS   2 
#define SD_SPI_MISO 10
#define SD_SPI_MOSI 4 
#define SD_SPI_CLK  9 

//INPUT
#define INP_SW_DO   38
#define INP_SW_D1   39
#define INP_SW_D2   34
#define INP_BT_D0   37

//OUTPUT
#define NETWORK_IND 2
#define MODBUS_IND  4
#define MESSAGE_IND 15

// BUTTON

#define BUTTON_GPIO 35


#endif