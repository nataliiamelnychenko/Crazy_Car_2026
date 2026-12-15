#include "driverGeneral.h"
#include "driverAktorik.h"
#include "driverSensors.h"
#include "driverLCD.h"
#include "driverCom.h"

void driverInit(void)
{
    driverSetSteering(0);

    driverESCinit();

    driverSensorsInit();

    driverLCDInit();        // Einheit 6: braucht SPI (halUSCIB1Init) und A0/Reset aus halGPIO
    driverComInit();        // Einheit 6: UART-Init steht nicht mehr in halInit()
}
