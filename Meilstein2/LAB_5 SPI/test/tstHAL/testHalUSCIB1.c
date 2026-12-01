#include <msp430.h>
#include "unity.h"
#include "testHalUSCIB1.h"
#include "halUSCIB1.h"
#include "halGPIO.h"
#include "halUCS.h"

#ifndef UCSSEL
#define UCSSEL UCSSEL_3            // Feldmaske (alle Bits gesetzt)
#endif
#ifndef UCMODE
#define UCMODE UCMODE_3
#endif

/*  Teiler:      SMCLK / SPI_FREQU = 2 500 000 / 100 000 = 25
 *  2 Bytes:     16 Bit / 100 kHz = 160 us (+ ISR-Laufzeit pro Byte)
 *  Zeitschranke: 1 ms, also gut das Sechsfache der berechneten Dauer.   */
#define SPI_BR_EXPECTED   (SMCLK_FREQU / SPI_FREQU)
#define SPI_TIMEOUT_US    1000
#define SPI_TEST_BYTE0    0xA5
#define SPI_TEST_BYTE1    0x3C

/*  Wartet in 1-us-Schritten, solange busy() 1 liefert, hoechstens timeoutUs.
    Liefert 1, wenn das Modul rechtzeitig frei wurde.                        */
static unsigned char waitWhileBusy(unsigned char (*busy)(void), unsigned int timeoutUs)
{
    while (busy() && timeoutUs > 0)
    {
        __delay_cycles(MCLK_FREQU / 1000000UL);     // 1 us
        timeoutUs--;
    }
    return busy() ? 0 : 1;
}

static void startTwoByteTransfer(void)
{
    LCD_Data.TxData.Data[0] = SPI_TEST_BYTE0;
    LCD_Data.TxData.Data[1] = SPI_TEST_BYTE1;
    LCD_Data.TxData.len = 2;
    halUSCIB1Transmit();
}

// ##### Konfiguration #####

static void spiIsMaster(void)
{
    TEST_ASSERT_BITS_HIGH(UCMST, UCB1CTL0);
}

static void spiIsSynchronous(void)
{
    TEST_ASSERT_BITS_HIGH(UCSYNC, UCB1CTL0);
}

static void spiIsThreePinMode(void)
{
    TEST_ASSERT_EQUAL_UINT(UCMODE_0, UCB1CTL0 & UCMODE);
}

static void spiIsEightBit(void)
{
    TEST_ASSERT_BITS_LOW(UC7BIT, UCB1CTL0);
}

static void spiIsMsbFirst(void)
{
    TEST_ASSERT_BITS_HIGH(UCMSB, UCB1CTL0);
}

static void clockIdlesHigh(void)                // CPOL = 1
{
    TEST_ASSERT_BITS_HIGH(UCCKPL, UCB1CTL0);
}

static void dataCapturedOnFirstEdge(void)       // CPHA = 0  <=>  UCCKPH = 1 beim MSP430
{
    TEST_ASSERT_BITS_HIGH(UCCKPH, UCB1CTL0);
}

static void clockSourceIsSMCLK(void)
{
    TEST_ASSERT_EQUAL_UINT(UCSSEL__SMCLK, UCB1CTL1 & UCSSEL);
}

static void dividerMatchesFrequency(void)
{
    TEST_ASSERT_EQUAL_UINT(SPI_BR_EXPECTED, UCB1BR0 | (UCB1BR1 << 8));
}

static void moduleIsReleasedFromReset(void)
{
    TEST_ASSERT_BITS_LOW(UCSWRST, UCB1CTL1);
}

static void rxInterruptIsEnabled(void)
{
    TEST_ASSERT_BITS_HIGH(UCRXIE, UCB1IE);
}

// ##### Zustand #####

static void notBusyWhenIdle(void)
{
    TEST_ASSERT_EQUAL_UINT8(0, halUSCIB1Busy());
}

static void chipSelectInactiveWhenIdle(void)
{
    TEST_ASSERT_BITS_HIGH(LCD_SPI_CS, P8OUT);
}

static void busyWhileTransferRuns(void)
{
    unsigned char busy;

    startTwoByteTransfer();
    busy = halUSCIB1Busy();                     // 1 Byte dauert 80 us, also sicher noch aktiv
    waitWhileBusy(halUSCIB1Busy, SPI_TIMEOUT_US);

    TEST_ASSERT_EQUAL_UINT8(1, busy);
}

// ##### Verhalten (prueft die ISR mit) #####

static void twoByteTransferFinishesInTime(void)
{
    startTwoByteTransfer();
    TEST_ASSERT_EQUAL_UINT8(1, waitWhileBusy(halUSCIB1Busy, SPI_TIMEOUT_US));
}

static void counterIsResetAfterTransfer(void)
{
    startTwoByteTransfer();
    waitWhileBusy(halUSCIB1Busy, SPI_TIMEOUT_US);
    TEST_ASSERT_EQUAL_UINT8(0, LCD_Data.TxData.cnt);   // naechste Uebertragung beginnt bei Byte 0
}

static void chipSelectReleasedAfterTransfer(void)
{
    startTwoByteTransfer();
    waitWhileBusy(halUSCIB1Busy, SPI_TIMEOUT_US);
    TEST_ASSERT_BITS_HIGH(LCD_SPI_CS, P8OUT);
}

static void zeroLengthStartsNoTransfer(void)
{
    LCD_Data.TxData.len = 0;
    halUSCIB1Transmit();
    TEST_ASSERT_EQUAL_UINT8(0, halUSCIB1Busy());
}

void testHalUSCIB1Run(void)
{
    RUN_TEST(spiIsMaster);
    RUN_TEST(spiIsSynchronous);
    RUN_TEST(spiIsThreePinMode);
    RUN_TEST(spiIsEightBit);
    RUN_TEST(spiIsMsbFirst);
    RUN_TEST(clockIdlesHigh);
    RUN_TEST(dataCapturedOnFirstEdge);
    RUN_TEST(clockSourceIsSMCLK);
    RUN_TEST(dividerMatchesFrequency);
    RUN_TEST(moduleIsReleasedFromReset);
    RUN_TEST(rxInterruptIsEnabled);

    RUN_TEST(notBusyWhenIdle);
    RUN_TEST(chipSelectInactiveWhenIdle);
    RUN_TEST(busyWhileTransferRuns);

    RUN_TEST(twoByteTransferFinishesInTime);
    RUN_TEST(counterIsResetAfterTransfer);
    RUN_TEST(chipSelectReleasedAfterTransfer);
    RUN_TEST(zeroLengthStartsNoTransfer);
}
