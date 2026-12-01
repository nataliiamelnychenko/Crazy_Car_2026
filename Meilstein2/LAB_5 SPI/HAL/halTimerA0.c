#include <msp430.h>
#include "halTimerA0.h"

#define RPM_WINDOW_TICKS 3905

volatile unsigned int edgeCount = 0;
volatile unsigned int edgeCountSnapshot = 0;
volatile unsigned long totalEdgeCount = 0;

void halTimerA0Init(void)
{
    // RPM_SENSOR: TA0.2 / CCI2A an P1.3
    P1SEL |= BIT3;
    P1DIR &= ~BIT3;

    // Timer stoppen und zurücksetzen
    TA0CTL = MC_0 | TACLR;

    // Timer-Takt: SMCLK / 64
    TA0EX0 = TAIDEX_7;

    // Messfenster: ca. 100 ms
    TA0CCR0 = RPM_WINDOW_TICKS;

    // Interrupt am Ende des Messfensters
    TA0CCTL0 = CCIE;

    // Capture auf beide Flanken
    TA0CCTL2 = CM_3 | CCIS_0 | SCS | CAP | CCIE;

    // Timer starten: SMCLK / 8, Up Mode
    TA0CTL = TASSEL_2 | ID_3 | MC_1 | TACLR;
}


// Messfenster-Interrupt: TIMER0_A0_VECTOR
#pragma vector = TIMER0_A0_VECTOR
__interrupt void TimerA0_CCR0_ISR(void)
{
    edgeCountSnapshot = edgeCount;

    totalEdgeCount += edgeCount;

    edgeCount = 0;
}


// Capture-Interrupt: TIMER0_A1_VECTOR
#pragma vector = TIMER0_A1_VECTOR
__interrupt void TimerA0_CCR2_ISR(void)
{
    switch (__even_in_range(TA0IV, 14))
    {
        case  TA0IV_TACCR2:
            edgeCount++;
            break;

        default:
            break;
    }
}


unsigned int halTimerA0GetEdgeCount(void)
{
    return edgeCountSnapshot;
}


unsigned long halTimerA0GetTotalEdgeCount(void)
{
    unsigned long result;

    // 32-Bit-Wert atomar lesen
    unsigned int gie = __get_SR_register() & GIE;
    __disable_interrupt();

    result = totalEdgeCount;

    if (gie)
        __enable_interrupt();

    return result;
}
