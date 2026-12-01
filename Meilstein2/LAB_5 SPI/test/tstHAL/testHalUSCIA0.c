#include <msp430.h>
#include "unity.h"
#include "testHalUSCIA0.h"
#include "halUSCIA0.h"
#include "halGeneral.h"
#include "halUCS.h"

#ifndef UCSSEL
#define UCSSEL UCSSEL_3            // Feldmaske (alle Bits gesetzt)
#endif
#ifndef UCBRS
#define UCBRS UCBRS_7
#endif

/*  Baudrate 57600 bei SMCLK 2,5 MHz:
 *    2 500 000 / 57 600 = 43,40  ->  UCBR  = 43
 *    0,40 * 8 = 3,2              ->  UCBRS = 3
 *
 *  Sendedauer: 1 Zeichen = 10 Bit (Start + 8 + Stopp) / 57600 = 174 us
 *              4 Zeichen = 694 us  -> Zeitschranke 2 ms                  */
#define UART_BR_EXPECTED    (SMCLK_FREQU / UART_BAUDRATE)
#define UART_BRS_EXPECTED   ((unsigned char)((((SMCLK_FREQU % UART_BAUDRATE) * 8UL) / UART_BAUDRATE) << 1))
#define UART_TIMEOUT_US     2000

// Muss bis zum Ende der Uebertragung gueltig bleiben -> static
static const unsigned char testMsg[] = {'T', 'E', 'S', 'T'};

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

// ##### Konfiguration #####

static void uartIsAsynchronous(void)
{
    TEST_ASSERT_BITS_LOW(UCSYNC, UCA0CTL0);
}

static void uartHasEightDataBits(void)
{
    TEST_ASSERT_BITS_LOW(UC7BIT, UCA0CTL0);
}

static void uartHasNoParity(void)
{
    TEST_ASSERT_BITS_LOW(UCPEN, UCA0CTL0);
}

static void uartHasOneStopBit(void)
{
    TEST_ASSERT_BITS_LOW(UCSPB, UCA0CTL0);
}

static void uartIsLsbFirst(void)
{
    TEST_ASSERT_BITS_LOW(UCMSB, UCA0CTL0);
}

static void clockSourceIsSMCLK(void)
{
    TEST_ASSERT_EQUAL_UINT(UCSSEL__SMCLK, UCA0CTL1 & UCSSEL);
}

static void baudDividerMatchesBaudrate(void)
{
    TEST_ASSERT_EQUAL_UINT(UART_BR_EXPECTED, UCA0BR0 | (UCA0BR1 << 8));
}

static void modulatorMatchesBaudrate(void)
{
    TEST_ASSERT_EQUAL_UINT8(UART_BRS_EXPECTED, UCA0MCTL & UCBRS);
}

// ##### Zustand / Schnittstelle #####

static void notBusyWhenIdle(void)
{
    TEST_ASSERT_EQUAL_UINT8(0, halUSCIA0TxBusy());
}

static void sendIsAccepted(void)
{
    unsigned char accepted = halUSCIA0Send(testMsg, sizeof(testMsg));
    waitWhileBusy(halUSCIA0TxBusy, UART_TIMEOUT_US);
    TEST_ASSERT_EQUAL_UINT8(1, accepted);
}

static void busyAfterSend(void)
{
    unsigned char busy;

    halUSCIA0Send(testMsg, sizeof(testMsg));
    busy = halUSCIA0TxBusy();
    waitWhileBusy(halUSCIA0TxBusy, UART_TIMEOUT_US);

    TEST_ASSERT_EQUAL_UINT8(1, busy);
}

static void freeAgainAfterSendDuration(void)
{
    halUSCIA0Send(testMsg, sizeof(testMsg));
    TEST_ASSERT_EQUAL_UINT8(1, waitWhileBusy(halUSCIA0TxBusy, UART_TIMEOUT_US));
}

static void sendRejectedWhileBusy(void)
{
    unsigned char second;

    halUSCIA0Send(testMsg, sizeof(testMsg));
    second = halUSCIA0Send(testMsg, sizeof(testMsg));
    waitWhileBusy(halUSCIA0TxBusy, UART_TIMEOUT_US);

    TEST_ASSERT_EQUAL_UINT8(0, second);
}

static void sendWithZeroLengthRejected(void)
{
    TEST_ASSERT_EQUAL_UINT8(0, halUSCIA0Send(testMsg, 0));
}

void testHalUSCIA0Run(void)
{
    RUN_TEST(uartIsAsynchronous);
    RUN_TEST(uartHasEightDataBits);
    RUN_TEST(uartHasNoParity);
    RUN_TEST(uartHasOneStopBit);
    RUN_TEST(uartIsLsbFirst);
    RUN_TEST(clockSourceIsSMCLK);
    RUN_TEST(baudDividerMatchesBaudrate);
    RUN_TEST(modulatorMatchesBaudrate);

    RUN_TEST(notBusyWhenIdle);
    RUN_TEST(sendIsAccepted);
    RUN_TEST(busyAfterSend);
    RUN_TEST(freeAgainAfterSendDuration);
    RUN_TEST(sendRejectedWhileBusy);
    RUN_TEST(sendWithZeroLengthRejected);
}
