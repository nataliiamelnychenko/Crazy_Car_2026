#include "unity.h"
#include "testDriverGeneral.h"
#include "testDriverAktorik.h"
#include "testDriverCleanUp.h"
#include "testDLCom.h"
#include "testDLLcd.h"

void driverInitTest(void)
{
    UNITY_BEGIN();

    testDriverCleanupEnable(1);
    testDriverAktorikRun();
    testDLComRun();         // Einheit 6: Frameformat, ohne PC
    testDLLcdRun();         // Einheit 6: Text/Zahlen, ohne Display (Spy)
    testDriverCleanupEnable(0);

    UNITY_END();
}
