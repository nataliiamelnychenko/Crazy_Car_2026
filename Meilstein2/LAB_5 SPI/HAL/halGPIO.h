#ifndef HALGPIO_H
#define HALGPIO_H
#include <msp430.h>

#define LCD_BL      BIT0    // P8.0
#define LCD_SPI_CS  BIT1    // P8.1
#define LCD_DATACMD BIT7    // P8.7

#define CS_LOW   (P8OUT &= ~LCD_SPI_CS)
#define CS_HIGH  (P8OUT |= LCD_SPI_CS)

void halGPOInit(void);

#endif
