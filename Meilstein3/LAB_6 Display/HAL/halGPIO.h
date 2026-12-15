#ifndef HALGPIO_H
#define HALGPIO_H
#include <msp430.h>
#include <stdbool.h>

// ##### Port 8: Display #####
#define LCD_BL          BIT0    // P8.0  Hintergrundbeleuchtung
#define LCD_SPI_CS      BIT1    // P8.1  Chip Select (gewoehnlicher Ausgang)
#define LCD_DATACMD     BIT7    // P8.7  A0: 0 = Befehl, 1 = Bilddaten (gewoehnlicher Ausgang)

// ##### Port 9: Display-Reset #####
// LCD /RES ist aktiv LOW: Pegel 0 = Reset aktiv.
// ACHTUNG: Pin im Schaltplan pruefen (Netz LCD_RESET). Hier P9.0 angenommen.
#define LCD_RESET_PIN   BIT0    // P9.0
#define LCD_RESET_DIR   P9DIR
#define LCD_RESET_OUT   P9OUT

#define CS_LOW   (P8OUT &= ~LCD_SPI_CS)
#define CS_HIGH  (P8OUT |= LCD_SPI_CS)

// ##### Port 1 #####
#define RPM_SENSOR       BIT3    // P1.3, TA0.2 (halTimerA0)
#define START_BUTTON     BIT6    // P1.6
#define STOP_BUTTON      BIT7    // P1.7

typedef struct {
    unsigned char active;        // 1 = Taste gedrueckt, noch nicht abgeholt
    unsigned char button;        // START_BUTTON / STOP_BUTTON
} ButtonCom;

extern volatile ButtonCom CCButton;

void halGPOInit(void);

// ##### Steuerleitungen des Displays (Einheit 6) #####
void halSetLCDCmd(void);                 // A0 = 0: die folgenden Bytes sind Befehle
void halSetLCDData(void);                // A0 = 1: die folgenden Bytes sind Bildpunkte
void halSetLCDReset(bool lcdResetOn);    // true = Reset aktiv (Pegel 0!)

#endif
