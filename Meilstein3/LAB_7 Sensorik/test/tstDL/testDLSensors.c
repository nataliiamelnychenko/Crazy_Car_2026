/*
 * testDLSensors.c - Einheit 7: Umrechnung Rohwert -> Millivolt.
 *
 * driverSensorsGetBatteryMv() holt den Rohwert ueber halADC12GetValue(),
 * also aus sensor_Data.ADCFiltered. Damit der Test dort einen BEKANNTEN Wert
 * hineinlegen kann, haelt er die DMA fuer die Dauer des Moduls an - sonst
 * ueberschreibt die DMA-ISR den Testwert 120 mal je Sekunde.
 * Am Ende wird die Kette wieder angestossen.
 */

#include <msp430.h>
#include "unity.h"
#include "testDLSensors.h"
#include "driverSensors.h"
#include "halADC12.h"

extern volatile ADC12Com sensor_Data;

#define FULL_SCALE_MV   (((unsigned long)ADC_VREF_MV * VBAT_DIVIDER_NUM) / VBAT_DIVIDER_DEN)

/* kleinster Rohwert, bei dem die Batterie NICHT mehr als leer gilt (aufgerundet) */
#define RAW_AT_WARN     ((((unsigned long)VBAT_WARN_MV * ADC_MAX_VALUE * VBAT_DIVIDER_DEN) + \
                          ((unsigned long)ADC_VREF_MV * VBAT_DIVIDER_NUM) - 1) /             \
                          ((unsigned long)ADC_VREF_MV * VBAT_DIVIDER_NUM))

static void setRaw(unsigned int raw)
{
    sensor_Data.ADCFiltered[ADC_CH_VBAT] = raw;
}

static void stopDma(void)
{
    DMA0CTL &= ~DMAEN;
}

/* DMA wieder einschalten und die Kette neu anstossen: Waehrend die DMA aus war,
   kann eine Sequenz fertig geworden sein. Dann steht ADC12IFG3 noch auf 1
   (die DMA hat ADC12MEM3 nicht gelesen) und ADC12ENC wurde nicht neu gesetzt -
   ohne die drei Zeilen unten liefe danach keine einzige Messung mehr. */
static void restartDma(void)
{
    DMA0CTL  |= DMAEN;
    ADC12IFG  = 0;
    ADC12CTL0 &= ~ADC12ENC;
    ADC12CTL0 |=  ADC12ENC;
}

// ##### Umrechnung #####

static void zeroRawIsZeroMv(void)
{
    setRaw(0);
    TEST_ASSERT_EQUAL_UINT(0, driverSensorsGetBatteryMv());
}

static void midRawIsHalfVoltage(void)
{
    setRaw((ADC_MAX_VALUE + 1) / 2);                                    // 2048
    TEST_ASSERT_UINT_WITHIN(2, FULL_SCALE_MV / 2, driverSensorsGetBatteryMv());
}

static void maxRawIsFullVoltage(void)          // der wertvollste Fall: Ueberlauf in 16 Bit?
{
    setRaw(ADC_MAX_VALUE);
    TEST_ASSERT_EQUAL_UINT(FULL_SCALE_MV, driverSensorsGetBatteryMv());
}

static void batteryLowSwitchesExactlyAtLimit(void)
{
    if (RAW_AT_WARN > ADC_MAX_VALUE)
    {
        TEST_IGNORE_MESSAGE("VBAT_WARN_MV nicht erreichbar - Spannungsteiler in driverSensors.h eintragen");
    }

    setRaw((unsigned int)RAW_AT_WARN);              // genau >= VBAT_WARN_MV
    TEST_ASSERT_EQUAL_UINT8(0, driverSensorsBatteryLow());

    setRaw((unsigned int)RAW_AT_WARN - 1);          // 1 Schritt darunter
    TEST_ASSERT_EQUAL_UINT8(1, driverSensorsBatteryLow());
}

static void zeroBatteryIsLow(void)
{
    setRaw(0);
    TEST_ASSERT_EQUAL_UINT8(1, driverSensorsBatteryLow());
}

void testDLSensorsRun(void)
{
    stopDma();

    RUN_TEST(zeroRawIsZeroMv);
    RUN_TEST(midRawIsHalfVoltage);
    RUN_TEST(maxRawIsFullVoltage);
    RUN_TEST(batteryLowSwitchesExactlyAtLimit);
    RUN_TEST(zeroBatteryIsLow);

    restartDma();
}
