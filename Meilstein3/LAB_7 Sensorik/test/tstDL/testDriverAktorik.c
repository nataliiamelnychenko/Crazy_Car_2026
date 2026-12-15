#include <msp430.h>
#include "unity.h"
#include "testDriverAktorik.h"
#include "driverAktorik.h"
#include "halTimerA1.h"

// Vorgegebene DL-Tests aus Einheit 4 (Testing.md), unveraendert uebernommen.

// ##### Lenkung #####

static void steeringCenterSetsMiddle(void)
{
    driverSetSteering(0);
    TEST_ASSERT_EQUAL_UINT(ST_MIDDLE, TA1CCR2);
}

static void steeringFullLeftSetsLeftLimit(void)
{
    driverSetSteering(-100);
    TEST_ASSERT_EQUAL_UINT(ST_maxLeft, TA1CCR2);
}

static void steeringFullRightSetsRightLimit(void)
{
    driverSetSteering(100);
    TEST_ASSERT_EQUAL_UINT(ST_maxRight, TA1CCR2);
}

static void steeringNeverExceedsLimits(void)
{
    driverSetSteering(127);
    TEST_ASSERT_EQUAL_UINT(ST_maxRight, TA1CCR2);

    driverSetSteering(-128);
    TEST_ASSERT_EQUAL_UINT(ST_maxLeft, TA1CCR2);
}

static void steeringIsMonotonic(void)
{
    unsigned int left, right;

    driverSetSteering(-50);
    left = TA1CCR2;

    driverSetSteering(50);
    right = TA1CCR2;

    TEST_ASSERT_GREATER_THAN(left, right);
}

// ##### Beschleunigung #####

static void throttleZeroSetsNeutral(void)
{
    driverSetThrottle(0);
    TEST_ASSERT_EQUAL_UINT(MaxBreak, TA1CCR1);
}

static void throttleFullForwardSetsMaximum(void)
{
    driverSetThrottle(100);
    TEST_ASSERT_EQUAL_UINT(MaxFPW, TA1CCR1);
}

static void throttleFullReverseSetsMinimum(void)
{
    driverSetThrottle(-100);
    TEST_ASSERT_EQUAL_UINT(MaxRPW, TA1CCR1);
}

static void throttleNeverExceedsLimits(void)
{
    driverSetThrottle(127);
    TEST_ASSERT_EQUAL_UINT(MaxFPW, TA1CCR1);

    driverSetThrottle(-128);
    TEST_ASSERT_EQUAL_UINT(MaxRPW, TA1CCR1);
}

void testDriverAktorikRun(void)
{
    RUN_TEST(steeringCenterSetsMiddle);
    RUN_TEST(steeringFullLeftSetsLeftLimit);
    RUN_TEST(steeringFullRightSetsRightLimit);
    RUN_TEST(steeringNeverExceedsLimits);
    RUN_TEST(steeringIsMonotonic);

    RUN_TEST(throttleZeroSetsNeutral);
    RUN_TEST(throttleFullForwardSetsMaximum);
    RUN_TEST(throttleFullReverseSetsMinimum);
    RUN_TEST(throttleNeverExceedsLimits);
}
