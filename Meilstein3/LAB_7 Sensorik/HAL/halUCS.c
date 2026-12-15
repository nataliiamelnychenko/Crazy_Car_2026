#include <msp430.h>
#include "halUCS.h"

void halUCSInit(void)
{

    UCSCTL6 &= ~XT2BYPASS;
    UCSCTL6 &= ~XT2OFF;
    UCSCTL3 |= SELREF_2;
    UCSCTL4 |= SELA_2;

    while (SFRIFG1 & OFIFG)
    {
        UCSCTL7 &= ~(XT2OFFG + DCOFFG + XT1HFOFFG + XT1LFOFFG);
        SFRIFG1 &= ~OFIFG;
    }

    UCSCTL6 &= ~XT2DRIVE_3;
    UCSCTL6 |= XT2DRIVE_2;

    UCSCTL4 |= SELS__XT2CLK;
    UCSCTL4 |= SELM__XT2CLK;

    UCSCTL5 |= DIVS_3;
}



/* Blockierendes Warten (aus Lab_3 "Blockierendes Warten" uebernommen).
   Nur fuer Initialisierungen (LCD-Reset, ToF-Boot) - nicht in der Regelung! */
void delayMsBlocked(unsigned int ms)
{
    while (ms--)
    {
        __delay_cycles(MCLK_FREQU / 1000);  // 20000 Takte = 1 ms
    }
}
