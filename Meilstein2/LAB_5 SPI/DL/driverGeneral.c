#include "driverGeneral.h"
#include "driverAktorik.h"
#include "driverSensors.h"

void driverInit(void)
{
    driverSetSteering(0);

    driverESCinit();

    driverSensorsInit();
}
