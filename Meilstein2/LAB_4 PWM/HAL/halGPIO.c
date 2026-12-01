#include <msp430.h>
#include "halGPIO.h"

volatile ButtonCom CCButton = {0, 0};

void halGPOInit(void)
{
    P7SEL |= BIT2 | BIT3;  // XT2-Quarz aktivieren

    P3SEL |= BIT4;         // SMCLK auf P3.4 ausgeben
    P3DIR |= BIT4;         // P3.4 als Ausgang konfigurieren

    // Start-/Stopptaste: Eingang, Pull-Up, Interrupt auf fallende Flanke
    P1DIR &= ~(START_BUTTON | STOP_BUTTON);
    P1REN |=  (START_BUTTON | STOP_BUTTON);
    P1OUT |=  (START_BUTTON | STOP_BUTTON);
    P1IES |=  (START_BUTTON | STOP_BUTTON);
    P1IFG &= ~(START_BUTTON | STOP_BUTTON);
    P1IE  |=  (START_BUTTON | STOP_BUTTON);
}

#pragma vector = PORT1_VECTOR
__interrupt void Port_1(void)
{
    switch (__even_in_range(P1IV, P1IV_P1IFG7))   // Lesen loescht das Flag
    {
        case P1IV_P1IFG6:
            CCButton.active = 1;
            CCButton.button = START_BUTTON;
            break;

        case P1IV_P1IFG7:
            CCButton.active = 1;
            CCButton.button = STOP_BUTTON;
            break;

        default:
            break;
    }
}
