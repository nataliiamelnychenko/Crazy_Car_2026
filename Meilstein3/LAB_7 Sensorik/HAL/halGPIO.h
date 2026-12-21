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

// ##### Port 6: Analogeingaenge (Einheit 7) #####
// Feste Analogfunktion: nur PxSEL, keine Richtung noetig.
#define DISTANCE_RIGHT   BIT0    // P6.0 / A0  Sharp rechts
#define DISTANCE_LEFT    BIT1    // P6.1 / A1  Sharp links
#define DISTANCE_FRONT   BIT2    // P6.2 / A2  Sharp vorne
#define VBAT_MEASURE     BIT3    // P6.3 / A3  Batteriespannung (ueber Spannungsteiler)

// ##### Freigabeleitungen der Sharp-Sensoren (Einheit 7) #####
// Laut Schaltplan V5.0 (Blatt 3 MCU, Blatt 5 Sensors: Stecker CO6/CO7/CO8 Pin 2)
// liegen die drei Leitungen auf drei verschiedenen Ports. High = Sensor an.
#define SHARP_EN_CONFIGURED   1
#define SHARP_EN_RIGHT_DIR    P9DIR     // P9.7, MCU-Pin 75, DISTANCE_RIGHT_EN
#define SHARP_EN_RIGHT_OUT    P9OUT
#define SHARP_EN_RIGHT_PIN    BIT7
#define SHARP_EN_LEFT_DIR     P6DIR     // P6.4, MCU-Pin 1,  DISTANCE_LEFT_EN
#define SHARP_EN_LEFT_OUT     P6OUT
#define SHARP_EN_LEFT_PIN     BIT4
#define SHARP_EN_FRONT_DIR    P3DIR     // P3.7, MCU-Pin 49, DISTANCE_FRONT_EN
#define SHARP_EN_FRONT_OUT    P3OUT
#define SHARP_EN_FRONT_PIN    BIT7

// ##### Port 2: XSHUT der ToF-Sensoren (Einheit 7, laut ToF.md) #####
// XSHUT low = Sensor im Reset (nicht am Bus), high = Sensor laeuft.
#define TOF_XSHUT_MID    BIT2    // P2.2
#define TOF_XSHUT_RIGHT  BIT3    // P2.3
#define TOF_XSHUT_LEFT   BIT4    // P2.4

// ##### Messpin fuer das Analog Discovery (Einheit 7) #####
// P2.5 = AUX_PIN_4 (MCU-Pin 22), im Schaltplan frei und am Stecker abgreifbar.
#define MEAS_PIN         BIT5    // P2.5
#define MEAS_PIN_HIGH    (P2OUT |=  MEAS_PIN)
#define MEAS_PIN_LOW     (P2OUT &= ~MEAS_PIN)
// Was der Messpin zeigt (Aufgabe "Messen am Analog Discovery"):
//   1 = Dauer der DMA-ISR  -> Abtasttakt (Frequenz) und Pulsbreite
//   2 = Dauer von driverSensorsFetch() in main -> Abfragedauer und Periode
#define MEAS_POINT       2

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

// ##### XSHUT der ToF-Sensoren (Einheit 7) #####
void halToFSetShut(unsigned char xshutPin, unsigned char level);   // 1 = Sensor laeuft, 0 = Reset

#endif
