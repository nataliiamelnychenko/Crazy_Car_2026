#include "unity.h"
#include "testDriverGeneral.h"
#include "testDriverAktorik.h"
#include "testDriverCleanUp.h"

void driverInitTest(void)
{
    UNITY_BEGIN();

    testDriverCleanupEnable(1);
    testDriverAktorikRun();
    testDriverCleanupEnable(0);

    UNITY_END();
}
