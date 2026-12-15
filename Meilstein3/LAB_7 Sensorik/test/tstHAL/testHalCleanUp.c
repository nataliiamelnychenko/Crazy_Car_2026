/*
 * testHalCleanUp.c
 *
 *  Created on: 02.10.2026
 *      Author: mayerflo
 */

#include <msp430.h>
#include "testHalCleanUp.h"
#include "halGPIO.h"
#include "halUCS.h"
#include "halUSCIA0.h"
#include "halUSCIB0.h"
#include "halUSCIB1.h"
#include "halADC12.h"

extern volatile ADC12Com sensor_Data;

extern volatile ButtonCom CCButton;

// UART-Zustand aus halSharedUART.h (definiert in halGeneral.c).
// Wird NUR hier aufgeraeumt - ab Einheit 7 greift ein zweites Modul darauf zu.
extern volatile unsigned char uartRxArray[UART_RX_MAX];
extern volatile unsigned char uartRxComplete;
extern unsigned char uartRxPos;
extern unsigned char uartSyncLen;
extern unsigned char uartFrameLen;
extern volatile unsigned char uartTxLen;

// I2C-Fehlerflag aus halUSCIB0.c
extern volatile unsigned char i2cError;

#define CLEANUP_TIMEOUT_US 5000

static void waitWhileBusy(unsigned char (*busy)(void))
{
    unsigned int t = CLEANUP_TIMEOUT_US;
    while (busy() && t > 0)
    {
        __delay_cycles(MCLK_FREQU / 1000000UL);
        t--;
    }
}

void testHalCleanupAll(void)
{
    unsigned char i;

    // halGPIO
    CCButton.active = 0;
    CCButton.button = 0;

    // SPI: laufende Uebertragung abwarten, Laenge zuruecksetzen
    waitWhileBusy(halUSCIB1Busy);
    LCD_Data.TxData.len = 0;
    LCD_Data.TxData.cnt = 0;
    LCD_Data.Status.B.TxSuc = 1;
    CS_HIGH;

    // UART: Senden abwarten, Empfang aus, gemeinsamen Zustand zuruecksetzen
    waitWhileBusy(halUSCIA0TxBusy);
    halUSCIA0Stop();
    uartTxLen      = 0;
    uartRxComplete = 0;
    uartRxPos      = 0;
    uartSyncLen    = 0;
    uartFrameLen   = 0;
    for (i = 0; i < UART_RX_MAX; i++) uartRxArray[i] = 0;    // Einheit 6: eingeschleuste Testframes weg

    // I2C: Uebertragung abwarten, Fehlerflag loeschen
    waitWhileBusy(halI2CBusy);
    i2cError = 0;

    // Einheit 7: Messwerte und Fertig-Bit auf Ausgangszustand.
    // (Die DMA laeuft weiter und fuellt sie beim naechsten Satz neu -
    //  wer sie anhaelt, schaltet sie selbst wieder ein, siehe testDLSensors.)
    for (i = 0; i < ADC_CHANNELS; i++)
    {
        sensor_Data.ADCBuffer[i]   = 0;
        sensor_Data.ADCFiltered[i] = 0;
    }
    sensor_Data.Status.B.ADCrdy = 0;

    // Modulkonfiguration aus halInit() wird bewusst NICHT angefasst.
}
