#include <msp430.h>
#include "halGeneral.h"
#include "halGPIO.h"
#include "halTimerA1.h"
#include "driverGeneral.h"
#include "driverAktorik.h"
#include "halUSCIB1.h"
#include "halUSCIA0.h"
#include "halUSCIB0.h"

// Tests: VOR dem ersten Lauf den ESC ausschalten (DL-Tests setzen kurz Vollgas als Pulsbreite).
// Fuer den Normalbetrieb auskommentieren.
//#define RUN_TESTS

#ifdef RUN_TESTS
#include "testHalGeneral.h"
#include "testDriverGeneral.h"
#endif

//static const unsigned char uartSync[] = {'A', 'B'};
//static unsigned char uartRxFrame[4];

void main(void)
{

    P8DIR |= LCD_BL;

    halInit();

#ifdef RUN_TESTS
    halInitTest();          // direkt nach halInit(): PWM-Kanaele muessen noch auf 0 stehen
    driverInitTest();
#endif


    //driverInit();
    //halUSCIA0Start(uartSync, 2, 4);

    //SPI

    //LCD_Data.TxData.Data[0] = 0xA5;
    //LCD_Data.TxData.Data[1] = 0x3C;
    //LCD_Data.TxData.len = 2;

    // I2C: Schreib- und Lesezugriff auf Adresse 0x48 (Analog Discovery als I2C-Slave),
    // zyklisch in der Endlosschleife - so laesst sich jederzeit eine Aufzeichnung starten.
    static const unsigned char i2cTxData[] = {0x01, 0x02};
    static unsigned char i2cRxData[2] = {0};

    //UART

    static unsigned char uartMessage[] = "Hello from MSP430\r\n";

    while (1)
    {
        if (!halI2CBusy())
        {
            halI2CWriteRead(0x48, i2cTxData, sizeof(i2cTxData), i2cRxData, sizeof(i2cRxData));
        }
        __delay_cycles(2000000);        // ca. 100 ms bei 20 MHz MCLK


        /*if (halUSCIA0RxComplete())
        {
            halUSCIA0GetFrame(uartRxFrame);
        }


        if (LCD_Data.Status.B.TxSuc == 1)
        {
            halUSCIB1Transmit();
        }

        if (!halUSCIA0TxBusy())
        {
            halUSCIA0Send(uartMessage, sizeof(uartMessage) - 1);
        }*/
    }
}
