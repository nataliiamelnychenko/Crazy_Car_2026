/*
 * testDLCom.c - Einheit 6: Frameformat packen und auspacken.
 *
 * Reine Logik, kein PC noetig:
 *  - Senden:    comTxFrame ist in driverCom.c global (nicht static). Per
 *               "extern" kommt der Test an den Puffer, ohne den Treiber zu aendern.
 *  - Empfangen: Der Test legt einen fertigen Frame in den gemeinsamen
 *               UART-Empfangspuffer (halSharedUART.h) und setzt uartRxComplete -
 *               so, als haette die ISR ihn empfangen.
 */

#include "unity.h"
#include "testDLCom.h"
#include "driverCom.h"

// ##### Zugang zu den Puffern #####
extern unsigned char comTxFrame[COM_TX_LEN];

extern volatile unsigned char uartRxArray[];
extern volatile unsigned char uartRxComplete;
extern unsigned char uartFrameLen;
extern volatile unsigned char uartTxLen;

#define TEST_CMD        1
#define TEST_VALUE      100
#define OTHER_CMD       9
#define OTHER_VALUE     1234
#define VAL_4095        4095u
#define IDX_VALUE(i)    (COM_TX_HEADER + 2 * (i))      // erstes Byte des i-ten Werts

static const unsigned int countingVals[COM_TX_VAL_COUNT] = {0x0102, 0x0304, 0x0506, 0x0708};

/* Frame so ablegen, als haette die Empfangs-ISR ihn gesammelt */
static void injectHostFrame(unsigned char cmd, unsigned int value, unsigned char end2)
{
    uartRxArray[0]               = COM_HOST_START_1;
    uartRxArray[1]               = COM_HOST_START_2;
    uartRxArray[COM_RX_CMD]      = cmd;
    uartRxArray[COM_RX_VAL_HIGH] = (unsigned char)(value >> 8);
    uartRxArray[COM_RX_VAL_LOW]  = (unsigned char)(value & 0xFF);
    uartRxArray[COM_RX_END_1]    = COM_HOST_END_1;
    uartRxArray[COM_RX_END_2]    = end2;
    uartFrameLen   = COM_RX_LEN;
    uartRxComplete = 1;
}

// ##### Senden #####

static void frameStartsWithCarStart(void)
{
    driverComSend(comTestVals);
    TEST_ASSERT_EQUAL_UINT8(COM_CAR_START_1, comTxFrame[0]);
    TEST_ASSERT_EQUAL_UINT8(COM_CAR_START_2, comTxFrame[1]);
}

static void frameEndsWithCarEndAtComTxLen(void)
{
    driverComSend(comTestVals);
    TEST_ASSERT_EQUAL_UINT8(COM_CAR_END_1, comTxFrame[COM_TX_LEN - 2]);
    TEST_ASSERT_EQUAL_UINT8(COM_CAR_END_2, comTxFrame[COM_TX_LEN - 1]);
}

static void value4095IsHighByteFirst(void)
{
    unsigned int vals[COM_TX_VAL_COUNT] = {0};

    vals[1] = VAL_4095;                         // 0x0FFF: beide Bytes verschieden
    driverComSend(vals);

    TEST_ASSERT_EQUAL_UINT8(VAL_4095 >> 8,   comTxFrame[IDX_VALUE(1)]);       // 15
    TEST_ASSERT_EQUAL_UINT8(VAL_4095 & 0xFF, comTxFrame[IDX_VALUE(1) + 1]);   // 255
}

static void allValuesAreInFrame(void)
{
    unsigned char i;

    driverComSend(countingVals);

    for (i = 0; i < COM_TX_VAL_COUNT; i++)
    {
        TEST_ASSERT_EQUAL_UINT8(countingVals[i] >> 8,   comTxFrame[IDX_VALUE(i)]);
        TEST_ASSERT_EQUAL_UINT8(countingVals[i] & 0xFF, comTxFrame[IDX_VALUE(i) + 1]);
    }
}

static void sendWhileBusyReturnsZeroAndKeepsFrame(void)
{
    unsigned char result;

    driverComSend(comTestVals);                 // bekannter Inhalt im Puffer
    while (uartTxLen > 0);                      // ~2 ms, bis der Frame draussen ist
    uartTxLen = 1;                              // "Sender belegt" vortaeuschen (TX-Interrupt ist aus)

    result = driverComSend(countingVals);
    uartTxLen = 0;

    TEST_ASSERT_EQUAL_UINT8(0, result);
    TEST_ASSERT_EQUAL_UINT8(comTestVals[1] >> 8, comTxFrame[IDX_VALUE(1)]);  // nicht ueberschrieben
}

// ##### Empfangen #####

static void validFrameIsUnpacked(void)
{
    unsigned char cmd = 0;
    unsigned int  value = 0;

    injectHostFrame(TEST_CMD, TEST_VALUE, COM_HOST_END_2);

    TEST_ASSERT_EQUAL_UINT8(1, driverComReceive(&cmd, &value));
    TEST_ASSERT_EQUAL_UINT8(TEST_CMD, cmd);
    TEST_ASSERT_EQUAL_UINT(TEST_VALUE, value);
}

static void wrongFrameEndIsRejectedAndOutputsUntouched(void)
{
    unsigned char cmd = OTHER_CMD;
    unsigned int  value = OTHER_VALUE;

    injectHostFrame(TEST_CMD, TEST_VALUE, COM_CAR_END_2);     // falsches letztes Byte (C statt H)

    TEST_ASSERT_EQUAL_UINT8(0, driverComReceive(&cmd, &value));
    TEST_ASSERT_EQUAL_UINT8(OTHER_CMD, cmd);
    TEST_ASSERT_EQUAL_UINT(OTHER_VALUE, value);
}

static void noFrameReturnsZero(void)
{
    unsigned char cmd = OTHER_CMD;
    unsigned int  value = OTHER_VALUE;

    uartRxComplete = 0;

    TEST_ASSERT_EQUAL_UINT8(0, driverComReceive(&cmd, &value));
    TEST_ASSERT_EQUAL_UINT8(OTHER_CMD, cmd);
}

static void frameIsDeliveredOnlyOnce(void)
{
    unsigned char cmd;
    unsigned int  value;

    injectHostFrame(TEST_CMD, TEST_VALUE, COM_HOST_END_2);
    driverComReceive(&cmd, &value);

    TEST_ASSERT_EQUAL_UINT8(0, driverComReceive(&cmd, &value));   // halComGetFrame entnimmt
}

void testDLComRun(void)
{
    RUN_TEST(frameStartsWithCarStart);
    RUN_TEST(frameEndsWithCarEndAtComTxLen);
    RUN_TEST(value4095IsHighByteFirst);
    RUN_TEST(allValuesAreInFrame);
    RUN_TEST(sendWhileBusyReturnsZeroAndKeepsFrame);

    RUN_TEST(validFrameIsUnpacked);
    RUN_TEST(wrongFrameEndIsRejectedAndOutputsUntouched);
    RUN_TEST(noFrameReturnsZero);
    RUN_TEST(frameIsDeliveredOnlyOnce);
}
