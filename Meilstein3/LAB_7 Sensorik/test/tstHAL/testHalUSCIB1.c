#include <msp430.h>
#include "unity.h"
#include "testHalUSCIB1.h"
#include "halUSCIB1.h"
#include "halGPIO.h"
#include "halUCS.h"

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

static const unsigned char spiTestBytes[2] = {SPI_TEST_BYTE0, SPI_TEST_BYTE1};

static void startTwoByteTransfer(void)
{
    halUSCIB1Transmit(spiTestBytes, 2);         // Einheit 6: Bytes werden uebergeben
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

static void dataCapturedOnFirstEdge(void)       // Phase wie in halUSCIB1.h eingestellt
{
    TEST_ASSERT_EQUAL_HEX8(LCD_SPI_CKPH, UCB1CTL0 & UCCKPH);
}

static void dividerMatchesFrequency(void)
{
    TEST_ASSERT_EQUAL_UINT(SPI_BR_EXPECTED, UCB1BR0 | (UCB1BR1 << 8));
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

// ##### Einheit 6: Transmit mit Parametern #####

static void transmitCopiesBytesIntoBuffer(void)
{
    startTwoByteTransfer();
    waitWhileBusy(halUSCIB1Busy, SPI_TIMEOUT_US);
    TEST_ASSERT_EQUAL_UINT8(SPI_TEST_BYTE0, LCD_Data.TxData.Data[0]);
    TEST_ASSERT_EQUAL_UINT8(SPI_TEST_BYTE1, LCD_Data.TxData.Data[1]);
}

static void transmitWithZeroLengthDoesNothing(void)
{
    halUSCIB1Transmit(spiTestBytes, 0);
    TEST_ASSERT_EQUAL_UINT8(0, halUSCIB1Busy());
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

void testHalUSCIB1Run(void)
{
    RUN_TEST(spiIsMaster);
    RUN_TEST(spiIsSynchronous);
    RUN_TEST(spiIsEightBit);
    RUN_TEST(spiIsMsbFirst);
    RUN_TEST(clockIdlesHigh);
    RUN_TEST(dataCapturedOnFirstEdge);
    RUN_TEST(dividerMatchesFrequency);
    RUN_TEST(rxInterruptIsEnabled);

    RUN_TEST(notBusyWhenIdle);

    RUN_TEST(transmitCopiesBytesIntoBuffer);
    RUN_TEST(transmitWithZeroLengthDoesNothing);

    RUN_TEST(twoByteTransferFinishesInTime);
    RUN_TEST(counterIsResetAfterTransfer);
}
