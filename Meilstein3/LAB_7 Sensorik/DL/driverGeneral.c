#include "driverGeneral.h"
#include "driverAktorik.h"
#include "driverSensors.h"
#include "driverLCD.h"
#include "driverCom.h"
#include "driverTof.h"

void driverInit(void)
{
    driverSetSteering(0);

    // Display zuerst: die ESC-Initialisierung dauert ca. 9 s
    // (4 x 131 + 30 = 554 PWM-Perioden bei 60 Hz) - so sieht man, dass etwas passiert.
    driverLCDInit();        // Einheit 6: braucht SPI (halUSCIB1Init) und A0/Reset aus halGPIO
    driverLCDWriteText("ESC Init ~9 s ...", 17, 0, 0);

    driverESCinit();
    driverLCDClear();

    driverSensorsInit();

    driverComInit();        // Einheit 6: UART-Init steht nicht mehr in halInit()
    driverTofInit();        // Einheit 7: Adressvergabe ueber XSHUT, dauert ca. 50 ms je Sensor
}
