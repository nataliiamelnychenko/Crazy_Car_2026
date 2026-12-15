/*
 * testDLLcd.c - Einheit 6: Textausgabe und Zahlendarstellung.
 *
 * Der ST7565 gibt ueber SPI nichts zurueck. Pruefbar ist nur, was VOR dem
 * Senden entsteht. Dafuer setzt der Test den Zeiger driverLCDSpy: alle Bytes,
 * die driverLCDSend() verschicken wuerde, landen stattdessen in einem Protokoll.
 * Kein SPI, kein Display, kein Warten auf Hardware.
 */

#include "unity.h"
#include "testDLLcd.h"
#include "driverLCD.h"
#include "driverFonttable.h"

extern void (*driverLCDSpy)(const unsigned char *data, unsigned char dataLength, unsigned char isData);

#define LOG_MAX     32
#define LOG_BYTES   fonts_width_max      // je Eintrag die ersten 6 Bytes merken

typedef struct {
    unsigned char isData;
    unsigned char len;
    unsigned char data[LOG_BYTES];
} LcdLogEntry;

static LcdLogEntry lcdLog[LOG_MAX];
static unsigned char lcdLogCount;

static void spy(const unsigned char *data, unsigned char dataLength, unsigned char isData)
{
    unsigned char i;

    if (lcdLogCount >= LOG_MAX) return;

    lcdLog[lcdLogCount].isData = isData;
    lcdLog[lcdLogCount].len    = dataLength;
    for (i = 0; i < LOG_BYTES && i < dataLength; i++) lcdLog[lcdLogCount].data[i] = data[i];
    lcdLogCount++;
}

static void startSpy(void)
{
    lcdLogCount = 0;
    driverLCDSpy = spy;
}

/* Anzahl der Bilddaten-Eintraege (= ausgegebene Zeichen) */
static unsigned char countDataWrites(void)
{
    unsigned char i, n = 0;
    for (i = 0; i < lcdLogCount; i++) if (lcdLog[i].isData) n++;
    return n;
}

/* k-ter Bilddaten-Eintrag (0 = erstes Zeichen) */
static const LcdLogEntry *dataWrite(unsigned char k)
{
    unsigned char i;
    for (i = 0; i < lcdLogCount; i++)
    {
        if (lcdLog[i].isData)
        {
            if (k == 0) return &lcdLog[i];
            k--;
        }
    }
    return &lcdLog[0];
}

static void assertCharIs(unsigned char k, char expected)
{
    TEST_ASSERT_EQUAL_UINT8(fonts_width_max, dataWrite(k)->len);
    TEST_ASSERT_EQUAL_UINT8_ARRAY(font_table[(unsigned char)expected], dataWrite(k)->data, fonts_width_max);
}

/* Gibt es einen Positionsbefehl auf (page, col)? */
static unsigned char positionWasSet(unsigned char page, unsigned char col)
{
    unsigned char i;
    for (i = 0; i < lcdLogCount; i++)
    {
        if (!lcdLog[i].isData && lcdLog[i].len == 3 &&
            lcdLog[i].data[0] == SET_PAGE + page &&
            lcdLog[i].data[1] == MSB_COL_ADDR + (col >> 4) &&
            lcdLog[i].data[2] == LSB_COL_ADDR + (col & 0x0F))
        {
            return 1;
        }
    }
    return 0;
}

// ##### WriteUInt #####

static void zeroPrintsOneDigit(void)
{
    startSpy();
    driverLCDWriteUInt(0, 0, 0);
    TEST_ASSERT_EQUAL_UINT8(1, countDataWrites());
    assertCharIs(0, '0');
}

static void singleDigitIsPrinted(void)
{
    startSpy();
    driverLCDWriteUInt(7, 0, 0);
    TEST_ASSERT_EQUAL_UINT8(1, countDataWrites());
    assertCharIs(0, '7');
}

static void fiveDigitsInCorrectOrder(void)
{
    startSpy();
    driverLCDWriteUInt(12345, 0, 0);
    TEST_ASSERT_EQUAL_UINT8(5, countDataWrites());
    assertCharIs(0, '1');
    assertCharIs(1, '2');
    assertCharIs(2, '3');
    assertCharIs(3, '4');
    assertCharIs(4, '5');
}

// ##### WriteText #####

static void textWrapsToNextPage(void)
{
    // ab Spalte 120: 'A' passt noch (120..125), 'B' nicht mehr -> Seite 2, Spalte 0
    startSpy();
    driverLCDWriteText("AB", 2, 1, LCD_MAX_COLM - 8);
    TEST_ASSERT_EQUAL_UINT8(1, positionWasSet(1, LCD_MAX_COLM - 8));
    TEST_ASSERT_EQUAL_UINT8(1, positionWasSet(2, 0));
    TEST_ASSERT_EQUAL_UINT8(2, countDataWrites());
}

static void textFromColumn125LandsOnNextPage(void)
{
    startSpy();
    driverLCDWriteText("AB", 2, 1, 125);
    TEST_ASSERT_EQUAL_UINT8(1, positionWasSet(2, 0));
    TEST_ASSERT_EQUAL_UINT8(2, countDataWrites());
}

static void textStopsAfterLastPage(void)
{
    // letzte Seite, kurz vor Zeilenende: nur 'A' passt, dann ist Schluss
    startSpy();
    driverLCDWriteText("ABC", 3, LCD_MAX_ROW, LCD_MAX_COLM - 8);
    TEST_ASSERT_EQUAL_UINT8(1, countDataWrites());
}

static void unknownCharBecomesQuestionMark(void)
{
    const char text[1] = {(char)200};       // > 127: nicht in der Tabelle
    startSpy();
    driverLCDWriteText(text, 1, 0, 0);
    assertCharIs(0, '?');
}

void testDLLcdRun(void)
{
    RUN_TEST(zeroPrintsOneDigit);
    RUN_TEST(singleDigitIsPrinted);
    RUN_TEST(fiveDigitsInCorrectOrder);
    RUN_TEST(textWrapsToNextPage);
    RUN_TEST(textFromColumn125LandsOnNextPage);
    RUN_TEST(textStopsAfterLastPage);
    RUN_TEST(unknownCharBecomesQuestionMark);
}
