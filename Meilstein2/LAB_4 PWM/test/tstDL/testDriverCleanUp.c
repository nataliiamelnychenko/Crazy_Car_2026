#include "testDriverCleanUp.h"
#include "driverAktorik.h"

/*  tearDown() laeuft nach JEDEM Testfall, auch nach den HAL-Tests.
    Wuerde hier immer Lenkung/Gas gesetzt, stuenden TA1CCR1/2 schon nach dem
    ersten HAL-Test nicht mehr auf 0 - und der HAL-Test "kein Puls nach
    halInit()" schlaegt fehl. Deshalb raeumt dieses Modul nur auf, solange
    die DL-Tests laufen (gesetzt in driverInitTest()).                       */
static unsigned char driverTestsActive = 0;

void testDriverCleanupEnable(unsigned char enable)
{
    driverTestsActive = enable;
}

void testDriverCleanupAll(void)
{
    if (!driverTestsActive) return;

    driverSetSteering(0);
    driverSetThrottle(0);
}
