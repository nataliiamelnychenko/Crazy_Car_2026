/*
 * testGeneral.c
 *
 *  Created on: 02.10.2026
 *      Author: mayerflo
 */

#include <testHalCleanUp.h>
#include "unity.h"
#include "testHalGeneral.h"
#include "testDriverCleanUp.h"
#include "testHalGPIO.h"
#include "testHalTimerB0.h"
#include "testHalTimerA1.h"
#include "testHalTimerA0.h"
#include "testHalUSCIB1.h"
#include "testHalUSCIA0.h"
#include "testHalUSCIB0.h"

void setUp(void)    { }

void tearDown(void)
{
    testHalCleanupAll();
    testDriverCleanupAll();
}


void halInitTest(void)
{
    UNITY_BEGIN();

    testHalGPIORun();
    testHalTimerB0Run();
    testHalTimerA1Run();
    testHalTimerA0Run();
    testHalUSCIB1Run();
    testHalUSCIA0Run();
    testHalUSCIB0Run();

    UNITY_END();
}
