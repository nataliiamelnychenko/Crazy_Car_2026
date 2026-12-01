#include <msp430.h>
#include "halGPIO.h"

void halGPOInit(void)
{
    P7SEL |= BIT2 | BIT3;  // XT2-Quarz aktivieren

    P3SEL |= BIT4;         // SMCLK auf P3.4 ausgeben
    P3DIR |= BIT4;         // P3.4 als Ausgang konfigurieren
}
