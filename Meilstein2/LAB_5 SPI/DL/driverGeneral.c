#include "driverGeneral.h"
#include "driverAktorik.h"

void driverInit(void)
{
    driverSetSteering(0);

    driverESCinit();

    driverSensorsInit();
}
