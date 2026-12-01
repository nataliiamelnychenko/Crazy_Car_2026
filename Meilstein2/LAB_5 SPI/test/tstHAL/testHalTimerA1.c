#include <msp430.h>
#include "unity.h"
#include "testHalTimerA1.h"
#include "halTimerA1.h"
#include "halUCS.h"

// Feldmasken: aeltere msp430f5335.h kennen TASSEL, MC, ... nicht als Maske.
// Der Wert mit allen Bits gesetzt (z. B. TASSEL_3) ist genau die Maske.
#ifndef TASSEL
#define TASSEL TASSEL_3
#endif
#ifndef MC
#define MC MC_3
#endif
#ifndef ID
#define ID ID_3
#endif
#ifndef TAIDEX
#define TAIDEX TAIDEX_7
#endif
#ifndef OUTMOD
#define OUTMOD OUTMOD_7
#endif

/*  Erwartete Anzahl PWM-Perioden fuer den Periodenzaehler-Test:
 *
 *  Periodendauer bei 60 Hz:  T = 1 / 60 Hz = 16,67 ms
 *  Wartezeit:                500 ms
 *  Erwartete Perioden:       500 ms / 16,67 ms = 60 * 0,5 = 30
 *
 *  Toleranz +-1: Reset und Wartebeginn liegen irgendwo innerhalb einer
 *  laufenden Periode, dadurch kann eine Periode mehr oder weniger
 *  gezaehlt werden.                                                     */
#define WAIT_MS           500
#define EXPECTED_PERIODS  ((TIMERA1_PWM_FREQU * WAIT_MS) / 1000)   // 30
#define PERIOD_TOLERANCE  1

// ##### Hilfsfunktionen #####

static void waitMs500(void)
{
    // __delay_cycles braucht eine Konstante: 500 ms bei MCLK = 20 MHz
    __delay_cycles((MCLK_FREQU / 1000UL) * WAIT_MS);
}

// ##### Konfiguration #####

static void timerSourceIsSMCLK(void)
{
    TEST_ASSERT_EQUAL_UINT(TASSEL__SMCLK, TA1CTL & TASSEL);
}

static void timerRunsInUpMode(void)
{
    TEST_ASSERT_EQUAL_UINT(MC__UP, TA1CTL & MC);
}

static void inputDividerIsOne(void)
{
    TEST_ASSERT_EQUAL_UINT(ID__1, TA1CTL & ID);
}

static void expansionDividerIsOne(void)
{
    TEST_ASSERT_EQUAL_UINT(TAIDEX_0, TA1EX0 & TAIDEX);
}

static void periodMatchesCalculation(void)
{
    TEST_ASSERT_EQUAL_UINT(TIMERA1_PERIOD, TA1CCR0);
}

static void periodInterruptIsEnabled(void)
{
    TEST_ASSERT_BITS_HIGH(CCIE, TA1CCTL0);
}

static void throttleChannelIsResetSet(void)
{
    TEST_ASSERT_EQUAL_UINT(OUTMOD_7, TA1CCTL1 & OUTMOD);
}

static void steeringChannelIsResetSet(void)
{
    TEST_ASSERT_EQUAL_UINT(OUTMOD_7, TA1CCTL2 & OUTMOD);
}

// ##### Startzustand: kein Puls #####
// Nur gueltig, wenn die Tests direkt nach halInit() und VOR driverInit() laufen.

static void throttleHasNoPulseAfterInit(void)
{
    TEST_ASSERT_EQUAL_UINT(0, TA1CCR1);
}

static void steeringHasNoPulseAfterInit(void)
{
    TEST_ASSERT_EQUAL_UINT(0, TA1CCR2);
}

// ##### Schnittstelle #####

static void setSteeringWritesCCR2(void)
{
    unsigned int old = TA1CCR2;
    const unsigned int testWidth = TIMERA1_PERIOD / 10;

    halTimerA1SetSteering(testWidth);
    unsigned int actual = TA1CCR2;

    halTimerA1SetSteering(old);                 // Ausgangszustand wiederherstellen
    TEST_ASSERT_EQUAL_UINT(testWidth, actual);
}

static void setThrottleWritesCCR1(void)
{
    unsigned int old = TA1CCR1;
    const unsigned int testWidth = TIMERA1_PERIOD / 10;

    halTimerA1SetThrottle(testWidth);
    unsigned int actual = TA1CCR1;

    halTimerA1SetThrottle(old);                 // Ausgangszustand wiederherstellen
    TEST_ASSERT_EQUAL_UINT(testWidth, actual);
}

static void setSteeringDoesNotTouchThrottle(void)
{
    unsigned int oldSteer = TA1CCR2;
    unsigned int throttleBefore = TA1CCR1;

    halTimerA1SetSteering(TIMERA1_PERIOD / 10);
    unsigned int throttleAfter = TA1CCR1;

    halTimerA1SetSteering(oldSteer);
    TEST_ASSERT_EQUAL_UINT(throttleBefore, throttleAfter);
}

// ##### Verhalten: Periodenzaehler #####

static void periodCounterResetsToZero(void)
{
    halTimerA1ResetPeriodCnt();
    // Direkt danach hoechstens eine Periode (ISR kann genau jetzt kommen)
    TEST_ASSERT_UINT_WITHIN(1, 0, halTimerA1GetPeriodCnt());
}

static void periodCounterCountsSixtyPerSecond(void)
{
    halTimerA1ResetPeriodCnt();
    waitMs500();
    TEST_ASSERT_UINT_WITHIN(PERIOD_TOLERANCE, EXPECTED_PERIODS, halTimerA1GetPeriodCnt());
}

void testHalTimerA1Run(void)
{
    RUN_TEST(timerSourceIsSMCLK);
    RUN_TEST(timerRunsInUpMode);
    RUN_TEST(inputDividerIsOne);
    RUN_TEST(expansionDividerIsOne);
    RUN_TEST(periodMatchesCalculation);
    RUN_TEST(periodInterruptIsEnabled);
    RUN_TEST(throttleChannelIsResetSet);
    RUN_TEST(steeringChannelIsResetSet);

    RUN_TEST(throttleHasNoPulseAfterInit);
    RUN_TEST(steeringHasNoPulseAfterInit);

    RUN_TEST(setSteeringWritesCCR2);
    RUN_TEST(setThrottleWritesCCR1);
    RUN_TEST(setSteeringDoesNotTouchThrottle);

    RUN_TEST(periodCounterResetsToZero);
    RUN_TEST(periodCounterCountsSixtyPerSecond);
}
