#include <msp430.h>
#include "unity.h"
#include "testHalTimerB0.h"
#include "halTimerB0.h"
#include "halGPIO.h"
#include "halUCS.h"

// Feldmasken: die msp430f5335.h kennt TBSSEL, MC, ... nicht als Maske.
// Der Wert mit allen Bits gesetzt (z. B. TBSSEL_3) ist genau die Maske.
#ifndef TBSSEL
#define TBSSEL TBSSEL_3
#endif
#ifndef MC
#define MC MC_3
#endif
#ifndef ID
#define ID ID_3
#endif
#ifndef TBIDEX
#define TBIDEX TBIDEX_7
#endif

/*  ISR-Frequenz 4 Hz -> Backlight toggelt alle 250 ms.
    Nach 300 ms muss sich der Pegel also mindestens einmal geaendert haben. */
#define TOGGLE_WAIT_MS 300

// ##### Konfiguration #####

static void timerSourceIsSMCLK(void)
{
    TEST_ASSERT_EQUAL_UINT(TBSSEL_2, TB0CTL & TBSSEL);
}

static void timerRunsInUpMode(void)
{
    TEST_ASSERT_EQUAL_UINT(MC_1, TB0CTL & MC);
}

static void inputDividerIsFour(void)
{
    TEST_ASSERT_EQUAL_UINT(ID_2, TB0CTL & ID);
}

static void expansionDividerIsFive(void)
{
    TEST_ASSERT_EQUAL_UINT(TBIDEX_4, TB0EX0 & TBIDEX);
}

static void compareValueMatchesCalculation(void)
{
    TEST_ASSERT_EQUAL_UINT(TIMERB0_PERIOD, TB0CCR0);
}

static void compareInterruptIsEnabled(void)
{
    TEST_ASSERT_BITS_HIGH(CCIE, TB0CCTL0);
}

// ##### Verhalten #####

static void timerIsCounting(void)
{
    unsigned int before = TB0R;
    __delay_cycles(MCLK_FREQU / 100UL);            // 10 ms
    TEST_ASSERT_NOT_EQUAL(before, TB0R);
}

static void backlightToggles(void)
{
    unsigned char before = (P8OUT & LCD_BL) ? 1 : 0;
    __delay_cycles((MCLK_FREQU / 1000UL) * TOGGLE_WAIT_MS);
    TEST_ASSERT_NOT_EQUAL(before, (P8OUT & LCD_BL) ? 1 : 0);
}

void testHalTimerB0Run(void)
{
    RUN_TEST(timerSourceIsSMCLK);
    RUN_TEST(timerRunsInUpMode);
    RUN_TEST(inputDividerIsFour);
    RUN_TEST(expansionDividerIsFive);
    RUN_TEST(compareValueMatchesCalculation);
    RUN_TEST(compareInterruptIsEnabled);
    RUN_TEST(timerIsCounting);
    RUN_TEST(backlightToggles);
}
