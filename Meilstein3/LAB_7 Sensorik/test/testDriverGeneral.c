#include "unity.h"
#include "testDriverGeneral.h"
#include "testDriverAktorik.h"
#include "testDriverCleanUp.h"
#include "testDLCom.h"
#include "testDLLcd.h"
#include "testDLSensors.h"

void driverInitTest(void)
{
    UNITY_BEGIN();

    testDriverCleanupEnable(1);
    testDriverAktorikRun();
    testDLComRun();         // Einheit 6: Frameformat, ohne PC
    testDLLcdRun();         // Einheit 6: Text/Zahlen, ohne Display (Spy)
    testDLSensorsRun();     // Einheit 7: Rohwert -> mV, DMA waehrenddessen angehalten
    testDriverCleanupEnable(0);

    UNITY_END();
}
