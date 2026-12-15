#include <msp430.h>
#include "halTimerB0.h"
#include "halGPIO.h"
#include "halUCS.h"

void halTimerB0Init(void)
{
    TB0EX0 = TBIDEX_7;                      // Erweiterungsteiler /8

    TB0CCR0 = TimerB0SetDesTime;            // 324 -> 120 Hz
    TB0CCTL0 = CCIE;                        // CCR0-Interrupt (nur noch fuer das Backlight)

    // Einheit 7: Kanal 1 als Ausgang - liefert die Flanke fuer den ADC12 (ADC12SHS_3)
    TB0CCR1  = TimerB0TriggerCCR1;
    TB0CCTL1 = OUTMOD_7;                    // Reset/Set: eine steigende Flanke je Periode

    TB0CTL = TBSSEL_2 | ID_3 | MC_1 | TBCLR;
    // TBSSEL_2  SMCLK
    // ID_3      Teiler /8
    // MC_1      Up-Mode: 0 .. TB0CCR0
    // TBCLR     Zaehler auf 0
}

#pragma vector=TIMER0_B0_VECTOR
__interrupt void TimerB0_ISR(void)
{
    static unsigned char cnt = 0;

    if (++cnt >= BACKLIGHT_ISR_DIVIDER)     // 120 Hz -> alle 250 ms umschalten
    {
        cnt = 0;
        P8OUT ^= LCD_BL;
    }
}
