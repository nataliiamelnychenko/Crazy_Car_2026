/*
 * halDMA.c
 *
 * Einheit 7: halDMAInit() umgesetzt (TODO 1-7).
 *
 * Vorgegeben: die Serviceroutine. Sie enthaelt zwei Dinge, die man sich nicht
 * herleiten kann - die Mittelung und das Umschalten von ADC12ENC.
 * Ihre Arbeit: halDMAInit().
 */

#include <msp430.h>
#include "halADC12.h"
#include "halDMA.h"
#include "halGPIO.h"

extern volatile ADC12Com sensor_Data;


/* ########## eigene Arbeit ########## */

void halDMAInit(void)
{
    DMA0CTL &= ~DMAEN;                      // waehrend der Konfiguration aus

    // TODO 1: Repeated Block Transfer - ganzer Block je Ausloeser, Kanal bleibt danach scharf
    // TODO 2: Quell- und Zieladresse ruecken nach jedem Wort weiter (Woerter: kein DMAxxBYTE)
    // TODO 3: Interrupt des Kanals frei, altes Flag loeschen
    DMA0CTL = DMADT_5 | DMASRCINCR_3 | DMADSTINCR_3 | DMAIE;
    DMA0CTL &= ~DMAIFG;

    // TODO 4: Ausloeser = ADC12IFGx (Trigger 24). Bei einer Sequenz loest die
    //         Flagge der LETZTEN Wandlung aus (ADC12IFG3, wegen EOS auf MCTL3).
    DMACTL0 = (DMACTL0 & ~DMA0TSEL_31) | DMA0TSEL_24;

    // TODO 5: Quelle = ADC12MEM0, Ziel = ADCBuffer[0] (20-Bit-Adressregister)
    DMA0SA = (__SFR_FARPTR)&ADC12MEM0;
    DMA0DA = (__SFR_FARPTR)&sensor_Data.ADCBuffer[0];

    // TODO 6: Blockgroesse in Woertern
    DMA0SZ = DMA_BLOCK_SIZE;

    // TODO 7: Kanal einschalten
    DMA0CTL |= DMAEN;
}


/* ########## vorgegeben ########## */

/*
 * Laeuft, sobald ein vollstaendiger Block im Puffer steht - also nach jeder
 * ADC-Sequenz, rund 120 mal je Sekunde. Die CPU hat bis hierher nichts getan.
 */
#pragma vector = DMA_VECTOR
__interrupt void DMAISR(void)
{
    unsigned char i;

#if MEAS_POINT == 1
    MEAS_PIN_HIGH;                          // Messpin: Beginn der ISR
#endif

    // gleitender Mittelwert ueber zwei Messungen:
    // neuer Wert = (alter Wert + frischer Wert) / 2
    for (i = 0; i < DMA_BLOCK_SIZE; i++)
    {
        sensor_Data.ADCFiltered[i] = (sensor_Data.ADCFiltered[i] + sensor_Data.ADCBuffer[i]) >> 1;
    }

    sensor_Data.Status.B.ADCrdy = 1;        // ein frischer Satz liegt vor

    /*
     * ADC12ENC aus- und wieder einschalten.
     *
     * Ohne diese zwei Zeilen laeuft genau eine Sequenz und danach nie wieder.
     * Der ADC betrachtet die Sequenz als abgeschlossen und muss fuer die
     * naechste neu freigegeben werden. Das steht so in keinem Beispiel, kostet
     * aber einen halben Labornachmittag, wenn es fehlt.
     */
    ADC12CTL0 &= ~ADC12ENC;
    ADC12CTL0 |=  ADC12ENC;

    DMA0CTL &= ~DMAIFG;                     // Flag quittieren

#if MEAS_POINT == 1
    MEAS_PIN_LOW;                           // Messpin: Ende der ISR
#endif
}
