#include <msp430.h>
#include "unity.h"
#include "testHalTimerA0.h"
#include "halTimerA0.h"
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
#ifndef CM
#define CM CM_3
#endif
#ifndef CCIS
#define CCIS CCIS_3
#endif

/*  Messfenster:
 *
 *  Timertakt:     SMCLK / 64 = 2 500 000 Hz / 64 = 39 062,5 Hz
 *  Fensterlaenge: 100 ms  ->  39 062,5 * 0,1 = 3906 Ticks
 *  Up Mode zaehlt 0 ... CCR0, also CCR0 = 3906 - 1 = 3905
 *
 *  Wartezeit fuer die Ruhezustand-Tests: 250 ms = 2,5 Fenster.
 *  Damit ist sicher mindestens ein komplettes Fenster abgeschlossen
 *  und der Snapshot neu geschrieben worden.
 *
 *  Voraussetzung: Rad steht still (Fahrzeug aufgebockt, nicht drehen).  */
#define WAIT_MS 250

// ##### Hilfsfunktionen #####

static void waitMs250(void)
{
    __delay_cycles((MCLK_FREQU / 1000UL) * WAIT_MS);
}

// ##### Konfiguration: Timer #####

static void timerSourceIsSMCLK(void)
{
    TEST_ASSERT_EQUAL_UINT(TASSEL__SMCLK, TA0CTL & TASSEL);
}

static void timerRunsInUpMode(void)
{
    TEST_ASSERT_EQUAL_UINT(MC__UP, TA0CTL & MC);
}

static void inputDividerIsEight(void)
{
    TEST_ASSERT_EQUAL_UINT(ID__8, TA0CTL & ID);
}

static void expansionDividerIsEight(void)
{
    TEST_ASSERT_EQUAL_UINT(TAIDEX_7, TA0EX0 & TAIDEX);
}

static void windowMatchesCalculation(void)
{
    TEST_ASSERT_EQUAL_UINT(RPM_WINDOW_TICKS, TA0CCR0);
}

// ##### Konfiguration: Capture-Kanal #####

static void captureOnBothEdges(void)
{
    TEST_ASSERT_EQUAL_UINT(CM_3, TA0CCTL2 & CM);
}

static void captureIsSynchronous(void)
{
    TEST_ASSERT_BITS_HIGH(SCS, TA0CCTL2);
}

static void channelIsInCaptureMode(void)
{
    TEST_ASSERT_BITS_HIGH(CAP, TA0CCTL2);
}

static void captureInputIsCCIxA(void)
{
    TEST_ASSERT_EQUAL_UINT(CCIS_0, TA0CCTL2 & CCIS);
}

// ##### Interrupts #####

static void windowInterruptIsEnabled(void)
{
    TEST_ASSERT_BITS_HIGH(CCIE, TA0CCTL0);
}

static void captureInterruptIsEnabled(void)
{
    TEST_ASSERT_BITS_HIGH(CCIE, TA0CCTL2);
}

// ##### Verhalten: Ruhezustand #####

static void timerIsCounting(void)
{
    unsigned int before = TA0R;
    __delay_cycles(MCLK_FREQU / 1000UL);        // 1 ms ~ 39 Ticks
    TEST_ASSERT_NOT_EQUAL(before, TA0R);
}

static void noEdgesWhileWheelStands(void)
{
    waitMs250();
    TEST_ASSERT_EQUAL_UINT(0, halTimerA0GetEdgeCount());
}

static void totalCountStaysConstantWhileWheelStands(void)
{
    unsigned long before = halTimerA0GetTotalEdgeCount();
    waitMs250();
    TEST_ASSERT_EQUAL_UINT32(before, halTimerA0GetTotalEdgeCount());
}

void testHalTimerA0Run(void)
{
    RUN_TEST(timerSourceIsSMCLK);
    RUN_TEST(timerRunsInUpMode);
    RUN_TEST(inputDividerIsEight);
    RUN_TEST(expansionDividerIsEight);
    RUN_TEST(windowMatchesCalculation);

    RUN_TEST(captureOnBothEdges);
    RUN_TEST(captureIsSynchronous);
    RUN_TEST(channelIsInCaptureMode);
    RUN_TEST(captureInputIsCCIxA);

    RUN_TEST(windowInterruptIsEnabled);
    RUN_TEST(captureInterruptIsEnabled);

    RUN_TEST(timerIsCounting);
    RUN_TEST(noEdgesWhileWheelStands);
    RUN_TEST(totalCountStaysConstantWhileWheelStands);
}
