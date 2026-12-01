#include <msp430.h>
#include "halTimerB0.h"
#include "halGPIO.h"
#include "halUCS.h"

void halTimerB0Init(void)
{
    TB0EX0 = TBIDEX_4;

    TB0CCR0 = (SMCLK_FREQU / (4 * 5 * TIMERB0_ISR_FREQU)) - 1; // 31249

    TB0CCTL0 = CCIE;

    //CCIE erlaubt dem Timer, beim Erreichen des Vergleichswerts einen Interrupt auszulösen

    TB0CTL = TBSSEL_2 | ID_2 | MC_1 | TBCLR;

    // TBSSEL_2, Timer verwendet SMCLK
    // ID_2, Teilt den Takt durch 4
    // MC_1, Timer zählt von 0 bis TB0CCR0 und beginnt dann wieder bei 0
    // TBCLR, Setzt den Timerzähler beim Initialisieren auf 0 zurück
}
#pragma vector=TIMER0_B0_VECTOR
__interrupt void TimerB0_ISR(void)
{
    P8OUT ^= LCD_BL;
}
