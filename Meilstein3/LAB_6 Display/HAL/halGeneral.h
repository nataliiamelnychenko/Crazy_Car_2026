#ifndef HALGENERAL_H
#define HALGENERAL_H

#define UART_BAUDRATE  57600U       // Debug-UART (USCI_A0) - nur noch fuer testHalUSCIA0; im Betrieb gilt COM_BAUDRATE
#define I2C_FREQU      100000UL     // I2C-Bustakt (USCI_B0)

void halInit(void);

#endif
