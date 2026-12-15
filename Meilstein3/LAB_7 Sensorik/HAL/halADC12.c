/*
 * halADC12.c - Einheit 7, selbst geschrieben.
 *
 * Vier Kanaele A0..A3 als Sequenz, interne Referenz 2,5 V, 12 Bit,
 * ausgeloest von TB0.1 (120 Hz). Die Ergebnisse holt die DMA ab (halDMA.c),
 * deshalb gibt es hier KEINE Serviceroutine fuer den ADC12_VECTOR.
 *
 * Kette:  TB0.1 -> ADC12 (A0..A3) -> DMA0 -> sensor_Data.ADCBuffer -> DMA-ISR
 */

#include <msp430.h>
#include "halADC12.h"

extern volatile ADC12Com sensor_Data;       // definiert in halGeneral.c

void halADC12Init(void)
{
    // Konfiguration nur bei ADC12ENC = 0 moeglich
    ADC12CTL0 &= ~ADC12ENC;

    // Referenz: Modul REF uebernimmt (REFMSTR), 2,5 V, eingeschaltet
    REFCTL0 = REFMSTR | REFVSEL_2 | REFON;

    // Sample-Zeit lang (512 ADC12CLK-Takte ~ 410 us) fuer beide Felder,
    // Mehrfachwandlung (MSC): nach dem ersten Impuls laeuft die Sequenz allein weiter,
    // ADC einschalten
    ADC12CTL0 = ADC12SHT0_10 | ADC12SHT1_10 | ADC12MSC | ADC12ON;

    // Ausloeser TB0.1 (ADC12SHS_3), SAMPCON aus dem Sampling-Timer (ADC12SHP),
    // Taktquelle SMCLK (ADC12SSEL_3) durch 2 (ADC12DIV_1) = 1,25 MHz,
    // Betriebsart: Sequenz von Kanaelen (ADC12CONSEQ_1)
    ADC12CTL1 = ADC12SHS_3 | ADC12SHP | ADC12SSEL_3 | ADC12DIV_1 | ADC12CONSEQ_1;

    // Aufloesung 12 Bit
    ADC12CTL2 = ADC12RES_2;

    // Kanalzuordnung, jeweils gegen die interne Referenz (VR+ = VREF+, VR- = AVSS)
    ADC12MCTL0 = ADC12SREF_1 | ADC12INCH_0;                 // A0 Abstand rechts
    ADC12MCTL1 = ADC12SREF_1 | ADC12INCH_1;                 // A1 Abstand links
    ADC12MCTL2 = ADC12SREF_1 | ADC12INCH_2;                 // A2 Abstand vorne
    ADC12MCTL3 = ADC12SREF_1 | ADC12INCH_3 | ADC12EOS;      // A3 Batterie - Sequenzende!

    // kein ADC-Interrupt: die Flagge ADC12IFG3 dient nur als DMA-Ausloeser
    ADC12IE = 0;

    // ganz am Ende freigeben
    ADC12CTL0 |= ADC12ENC;
}

/*
 * Gefilterter Wert eines Kanals (gemittelt in der DMA-ISR), mit Bereichspruefung.
 * Einziger Weg, auf dem der Driver Layer an Messwerte kommt.
 */
unsigned int halADC12GetValue(unsigned char channel)
{
    if (channel >= ADC_CHANNELS) return 0;
    return sensor_Data.ADCFiltered[channel];
}
