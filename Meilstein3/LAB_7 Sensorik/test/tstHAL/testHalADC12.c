/*
 * testHalADC12.c - Einheit 7: Konfiguration von ADC12 und DMA.
 *
 * Pruefbar ist die Registerkonfiguration und dass die Kette
 * TB0.1 -> ADC12 -> DMA -> DMA-ISR ueberhaupt laeuft (ADCrdy wird gesetzt).
 * Ob ein Messwert STIMMT, ist ohne bekannte Spannung am Pin nicht pruefbar.
 */

#include <msp430.h>
#include "unity.h"
#include "testHalADC12.h"
#include "halADC12.h"
#include "halDMA.h"
#include "halUCS.h"

extern volatile ADC12Com sensor_Data;

// Feldmasken (alle Bits des Felds gesetzt)
#define REFVSEL_MASK    REFVSEL_3
#define RES_MASK        ADC12RES_3
#define SHS_MASK        ADC12SHS_3
#define CONSEQ_MASK     ADC12CONSEQ_3
#define DMADT_MASK      DMADT_7
#define TSEL0_MASK      DMA0TSEL_31

#define CHAIN_WAIT_MS   50      // 6 Perioden zu 8,3 ms - reicht sicher fuer einen Satz

// ##### ADC12 #####

static void referenceIs2V5AndOn(void)
{
    TEST_ASSERT_EQUAL_UINT(REFVSEL_2, REFCTL0 & REFVSEL_MASK);
    TEST_ASSERT_BITS_HIGH(REFON, REFCTL0);
}

static void resolutionIs12Bit(void)
{
    TEST_ASSERT_EQUAL_UINT(ADC12RES_2, ADC12CTL2 & RES_MASK);
}

static void triggerIsTimerB0Channel1(void)
{
    TEST_ASSERT_EQUAL_UINT(ADC12SHS_3, ADC12CTL1 & SHS_MASK);    // nicht ADC12SHS_0 (Softwarestart)
}

static void modeIsSequenceOfChannels(void)
{
    TEST_ASSERT_EQUAL_UINT(ADC12CONSEQ_1, ADC12CTL1 & CONSEQ_MASK);
}

static void onlyLastChannelHasEndOfSequence(void)
{
    TEST_ASSERT_BITS_LOW(ADC12EOS, ADC12MCTL0);
    TEST_ASSERT_BITS_LOW(ADC12EOS, ADC12MCTL1);
    TEST_ASSERT_BITS_LOW(ADC12EOS, ADC12MCTL2);
    TEST_ASSERT_BITS_HIGH(ADC12EOS, ADC12MCTL3);
}

static void converterIsEnabled(void)
{
    TEST_ASSERT_BITS_HIGH(ADC12ENC, ADC12CTL0);
}

static void noAdcInterruptIsUsed(void)
{
    TEST_ASSERT_EQUAL_UINT(0, ADC12IE);      // die DMA holt ab, keine ADC12-ISR
}

// ##### DMA #####

static void dmaIsRepeatedBlock(void)
{
    TEST_ASSERT_EQUAL_UINT(DMADT_5, DMA0CTL & DMADT_MASK);
}

static void dmaIsTriggeredByAdc(void)
{
    TEST_ASSERT_EQUAL_UINT(DMA0TSEL_24, DMACTL0 & TSEL0_MASK);
}

static void dmaBlockSizeMatchesBuffer(void)
{
    TEST_ASSERT_EQUAL_UINT(DMA_BLOCK_SIZE, DMA0SZ);
}

static void dmaDestinationIsAdcBuffer(void)
{
    // DMA0DA ist ein 20-Bit-Register: mit der Intrinsic-Funktion lesen (wie in den TI-Beispielen).
    // RAM liegt unter 64 kB, deshalb genuegt der Vergleich der unteren 16 Bit.
    unsigned long dest = __data16_read_addr((unsigned short)&DMA0DA);
    TEST_ASSERT_EQUAL_UINT((unsigned int)&sensor_Data.ADCBuffer[0], (unsigned int)dest);
}

static void dmaIsEnabled(void)
{
    TEST_ASSERT_BITS_HIGH(DMAEN, DMA0CTL);
}

// ##### Verhalten: laeuft die Kette? #####

static void chainDeliversNewSet(void)
{
    sensor_Data.Status.B.ADCrdy = 0;
    delayMsBlocked(CHAIN_WAIT_MS);
    TEST_ASSERT_EQUAL_UINT8(1, sensor_Data.Status.B.ADCrdy);
}

static void getValueRejectsInvalidChannel(void)
{
    TEST_ASSERT_EQUAL_UINT(0, halADC12GetValue(ADC_CHANNELS));
}

void testHalADC12Run(void)
{
    RUN_TEST(referenceIs2V5AndOn);
    RUN_TEST(resolutionIs12Bit);
    RUN_TEST(triggerIsTimerB0Channel1);
    RUN_TEST(modeIsSequenceOfChannels);
    RUN_TEST(onlyLastChannelHasEndOfSequence);
    RUN_TEST(converterIsEnabled);
    RUN_TEST(noAdcInterruptIsUsed);

    RUN_TEST(dmaIsRepeatedBlock);
    RUN_TEST(dmaIsTriggeredByAdc);
    RUN_TEST(dmaBlockSizeMatchesBuffer);
    RUN_TEST(dmaDestinationIsAdcBuffer);
    RUN_TEST(dmaIsEnabled);

    RUN_TEST(chainDeliversNewSet);
    RUN_TEST(getValueRejectsInvalidChannel);
}
