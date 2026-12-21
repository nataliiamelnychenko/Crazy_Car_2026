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

    // LCD GPIO-Ausgaenge: Backlight, Chip Select, A0 (kein PxSEL - einfache I/Os)
    P8DIR |= LCD_BL | LCD_SPI_CS | LCD_DATACMD;
    P8OUT |= LCD_SPI_CS;                    // CS inaktiv (high)

    // LCD-Reset: Ausgang, kein PxSEL. Startet auf 1 = Reset geloest,
    // driverLCDInit() zieht ihn dann gezielt fuer 25 ms auf 0.
    LCD_RESET_OUT |= LCD_RESET_PIN;
    LCD_RESET_DIR |= LCD_RESET_PIN;

    // SPI und AUX-UART
    P8SEL |= BIT2 | BIT3 | BIT4 | BIT5 | BIT6;

    // Einheit 7: Analogeingaenge A0..A3 - nur PxSEL, die Richtung ist egal
    P6SEL |= DISTANCE_RIGHT | DISTANCE_LEFT | DISTANCE_FRONT | VBAT_MEASURE;

    // Einheit 7: Sharp-Freigaben - gewoehnliche Ausgaenge, auf "an"
#if SHARP_EN_CONFIGURED
    SHARP_EN_RIGHT_DIR |= SHARP_EN_RIGHT_PIN;   SHARP_EN_RIGHT_OUT |= SHARP_EN_RIGHT_PIN;
    SHARP_EN_LEFT_DIR  |= SHARP_EN_LEFT_PIN;    SHARP_EN_LEFT_OUT  |= SHARP_EN_LEFT_PIN;
    SHARP_EN_FRONT_DIR |= SHARP_EN_FRONT_PIN;   SHARP_EN_FRONT_OUT |= SHARP_EN_FRONT_PIN;
#endif

    // Einheit 7: XSHUT - Ausgaenge, zunaechst low = alle ToF-Sensoren im Reset.
    // driverTofSetAllAddresses() gibt sie dann einzeln frei.
    P2OUT &= ~(TOF_XSHUT_LEFT | TOF_XSHUT_MID | TOF_XSHUT_RIGHT);
    P2DIR |=  (TOF_XSHUT_LEFT | TOF_XSHUT_MID | TOF_XSHUT_RIGHT);

    // Einheit 7: Messpin fuer das Analog Discovery - Ausgang, LOW
    P2OUT &= ~MEAS_PIN;
    P2DIR |=  MEAS_PIN;

    // Port Mapping freigeben
    PMAPPWD = 0x2D52;

    // I2C: UCB0
    P2MAP6 = PM_UCB0SDA;
    P2MAP7 = PM_UCB0SCL;

    // Debug-UART (USB): P2.0 = RXD, P2.1 = TXD (siehe UART.md / AnalogDiscovery.md).
    // In LAB_5 war das vertauscht - ohne diese Korrektur kommt kein Frame vom PC an.
    P2MAP0 = PM_UCA0RXD;
    P2MAP1 = PM_UCA0TXD;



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

// ##### Steuerleitungen des Displays #####

void halSetLCDCmd(void)                     // A0 = 0: die folgenden Bytes sind Befehle
{
    P8OUT &= ~LCD_DATACMD;
}

void halSetLCDData(void)                    // A0 = 1: die folgenden Bytes sind Bildpunkte
{
    P8OUT |= LCD_DATACMD;
}

void halSetLCDReset(bool lcdResetOn)
{
    // /RES ist aktiv LOW: "Reset aktiv" heisst Pegel 0, nicht 1.
    if (lcdResetOn) LCD_RESET_OUT &= ~LCD_RESET_PIN;
    else            LCD_RESET_OUT |=  LCD_RESET_PIN;
}

// ##### XSHUT der ToF-Sensoren #####

void halToFSetShut(unsigned char xshutPin, unsigned char level)
{
    // level == 1 -> Pin HIGH (Sensor laeuft), level == 0 -> Pin LOW (Sensor im Reset).
    // Nur die drei XSHUT-Bits zulassen, damit kein anderer Pin auf Port 2 umschaltet.
    xshutPin &= (TOF_XSHUT_LEFT | TOF_XSHUT_MID | TOF_XSHUT_RIGHT);

    if (level) P2OUT |=  xshutPin;
    else       P2OUT &= ~xshutPin;
}
