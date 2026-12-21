#include <msp430.h>
#include "unity.h"
#include "testHalTimerB0.h"
#include "halTimerB0.h"
#include "halGPIO.h"
#include "halUCS.h"

// ##### Hilfsfunktionen #####

static unsigned char backlightIsOn(void)
{
    return (P8OUT & LCD_BL) ? 1 : 0;
}

static unsigned int timerCountsWithin(unsigned int ms)
{
    unsigned int before = TB0R;
    delayMsBlocked(ms);
    return TB0R - before;
}

// ##### Konfiguration #####

static void timerSourceIsSMCLK(void)
{
    TEST_ASSERT_EQUAL_UINT(TBSSEL__SMCLK, TB0CTL & TBSSEL);
}

static void timerRunsInUpMode(void)
{
    TEST_ASSERT_EQUAL_UINT(MC__UP, TB0CTL & MC);
}

static void inputDividerIsEight(void)         // Einheit 7: ID_3 (/8)
{
    TEST_ASSERT_EQUAL_UINT(ID__8, TB0CTL & ID);
}

static void expansionDividerIsEight(void)     // Einheit 7: TBIDEX_7 (/8)
{
    TEST_ASSERT_EQUAL_UINT(TBIDEX__8, TB0EX0 & TBIDEX);
}

static void compareInterruptIsDisabled(void)    // Einheit 7: kein CCR0-Interrupt mehr
{
    TEST_ASSERT_BITS_LOW(CCIE, TB0CCTL0);
}

static void compareValueMatchesCalculation(void)
{
    TEST_ASSERT_EQUAL_UINT(TB0_ADC_CCR0, TB0CCR0);
}

// ##### Einheit 7: Ausloeser fuer den ADC #####

static void channel1IsResetSet(void)
{
    TEST_ASSERT_EQUAL_UINT(OUTMOD_7, TB0CCTL1 & OUTMOD);
}

static void ccr1IsBelowCcr0(void)               // sonst nie eine Flanke
{
    TEST_ASSERT_LESS_THAN_UINT(TB0CCR0, TB0CCR1);
}

// ##### Verhalten #####

static void timerIsCounting(void)
{
    TEST_ASSERT_GREATER_THAN(0, timerCountsWithin(10));
}

static void backlightTogglesWithinHalfPeriod(void)
{
    unsigned char before = backlightIsOn();

    delayMsBlocked(300);

    TEST_ASSERT_NOT_EQUAL(before, backlightIsOn());
}

void testHalTimerB0Run(void)
{
    RUN_TEST(timerSourceIsSMCLK);
    RUN_TEST(timerRunsInUpMode);
    RUN_TEST(inputDividerIsEight);
    RUN_TEST(expansionDividerIsEight);
    RUN_TEST(compareInterruptIsDisabled);
    RUN_TEST(compareValueMatchesCalculation);   // jetzt 324 -> 120 Hz
    RUN_TEST(channel1IsResetSet);
    RUN_TEST(ccr1IsBelowCcr0);
    //RUN_TEST(timerIsCounting);
    //RUN_TEST(backlightTogglesWithinHalfPeriod);
}
