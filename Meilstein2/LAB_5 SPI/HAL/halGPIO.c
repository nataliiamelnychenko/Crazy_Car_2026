#include <msp430.h>
#include "halGPIO.h"

volatile ButtonCom CCButton = {0, 0};

void halGPOInit(void)
{
    // XT2-Quarz
    P7SEL |= BIT2 | BIT3;

    // SMCLK-Ausgang auf P3.4
    P3SEL |= BIT4;
    P3DIR |= BIT4;

    // Debug UART: UCA0TXD auf P3.3
    P3SEL |= BIT3;

    // LCD GPIO-Ausgänge
    P8DIR |= LCD_BL | LCD_SPI_CS | LCD_DATACMD;

    // SPI und AUX-UART
    P8SEL |= BIT2 | BIT3 | BIT4 | BIT5 | BIT6;

    // Port Mapping freigeben
    PMAPPWD = 0x2D52;

    // I2C: UCB0
    P2MAP6 = PM_UCB0SDA;
    P2MAP7 = PM_UCB0SCL;

    P2MAP0 = PM_UCA0TXD;
    P2MAP1 = PM_UCA0RXD;



    // Port Mapping sperren
    PMAPPWD = 0x0000;

    // I2C-Pins aktivieren
    P2SEL |= BIT6 | BIT7 | BIT0 | BIT1;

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
