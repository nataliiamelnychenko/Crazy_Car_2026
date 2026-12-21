#include <msp430.h>
#include "halTimerB0.h"
#include "halGPIO.h"
#include "halUCS.h"

void halTimerB0Init(void)
{
    TB0EX0 = TBIDEX_7;                      // Erweiterungsteiler /8

    TB0CTL = TBSSEL_2 | ID_3 | MC_1 | TBCLR;
    // TBSSEL_2  SMCLK
    // ID_3      Teiler /8
    // MC_1      Up-Mode: 0 .. TB0CCR0
    // TBCLR     Zaehler auf 0

    // Einheit 7: TB0.1 loest den ADC aus, der CCR0-Interrupt aus Einheit 3 entfaellt
    TB0CCTL0 &= ~CCIE;          // CCR0-Interrupt aus Einheit 3 aus
    TB0CCTL1  = OUTMOD_7;       // eine Flanke je Periode auf TB0.1
    TB0CCR0   = TB0_ADC_CCR0;   // 120 Hz
    TB0CCR1   = TB0_ADC_CCR1;
}

/*
 * Einheit 3: Backlight-Blinken im CCR0-Interrupt - ab Einheit 7 aus,
 * TimerB0 ist jetzt nur noch der Ausloeser fuer den ADC.
 *
#pragma vector=TIMER0_B0_VECTOR
__interrupt void TimerB0_ISR(void)
{
    P8OUT ^= LCD_BL;
}
*/
