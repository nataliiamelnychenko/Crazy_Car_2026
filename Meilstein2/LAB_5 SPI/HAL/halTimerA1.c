#include <msp430.h>
#include "halTimerA1.h"
#include "halUCS.h"

volatile unsigned int timerA1PeriodCnt = 0;

void halTimerA1Init(void)
{
    // Configure PWM output pins
    P3SEL |= BIT2 | BIT3;
    P3DIR |= BIT2 | BIT3;

    // Stop and clear Timer A1
    TA1CTL = MC_0 | TACLR;

    // Set PWM period to 60 Hz
    TA1CCR0 = (SMCLK_FREQU / TIMERA1_PWM_FREQU) - 1; //41665

    // Enable Timer A1 period interrupt
    TA1CCTL0 = CCIE;

    // Configure PWM output modes
    TA1CCTL1 = OUTMOD_7;  // Throttle
    TA1CCTL2 = OUTMOD_7;  // Steering

    // Set initial PWM values to zero
    TA1CCR1 = 0;
    TA1CCR2 = 0;

    // Start Timer A1 in Up Mode using SMCLK
    TA1CTL = TASSEL_2 | ID_0 | MC_1 | TACLR;
}

void halTimerA1SetSteering(unsigned int pulseWidth)
{
    TA1CCR2 = pulseWidth;
}

void halTimerA1SetThrottle(unsigned int pulseWidth)
{
    TA1CCR1 = pulseWidth;
}

#pragma vector = TIMER1_A0_VECTOR
__interrupt void TimerA1_ISR(void)
{
    timerA1PeriodCnt++;
}

void halTimerA1ResetPeriodCnt(void)
{
    timerA1PeriodCnt = 0;
}

unsigned int halTimerA1GetPeriodCnt(void)
{
    return timerA1PeriodCnt;
}
