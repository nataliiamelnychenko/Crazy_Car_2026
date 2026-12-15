/*
 * driverLCD.c
 *
 * Vorgegeben: der Weg eines Bytes zum Display (driverLCDSend, WriteCommand,
 * WriteData), die Initialisierungssequenz, das Setzen der Position und
 * das Loeschen.
 * Eigene Arbeit: WriteText und WriteUInt (Einheit 6).
 */

#include "driverLCD.h"
#include "driverFonttable.h"
#include "halGPIO.h"
#include "halUSCIB1.h"
#include "halUCS.h"

const unsigned char emptyPage[LCD_MAX_COLM] = {0};

/*
 * Nur fuer die Tests (testDLLcd): Ist dieser Zeiger gesetzt, gehen die Bytes
 * NICHT an das SPI-Modul, sondern an die Testfunktion. So lassen sich die
 * erzeugten Befehle und Bilddaten pruefen, ohne Display und ohne Warten auf
 * Hardware. Im Betrieb ist er 0 und kostet nur einen Vergleich.
 */
void (*driverLCDSpy)(const unsigned char *data, unsigned char dataLength, unsigned char isData) = 0;

/* ########## vorgegeben ########## */

/*
 * Der Weg jedes Bytes zum Display: warten, bis die vorige Uebertragung
 * durch ist, A0 passend setzen, Uebertragung anstossen. Kopieren und
 * Chip Select macht seit Einheit 6 halUSCIB1Transmit().
 */
void driverLCDSend(const unsigned char *data, unsigned char dataLength, unsigned char isData)
{
    if (driverLCDSpy)                       // Testbetrieb: Bytes abfangen
    {
        driverLCDSpy(data, dataLength, isData);
        return;
    }

    while (halUSCIB1Busy());                // vorherige Uebertragung abwarten

    if (isData) halSetLCDData();            // A0 = 1: die Bytes sind Bildpunkte
    else        halSetLCDCmd();             // A0 = 0: die Bytes sind Befehle

    halUSCIB1Transmit(data, dataLength);    // kopiert in LCD_Data und startet
}

void driverLCDWriteCommand(const unsigned char *data, unsigned char dataLength)
{
    driverLCDSend(data, dataLength, 0);
}

void driverLCDWriteData(const unsigned char *data, unsigned char dataLength)
{
    driverLCDSend(data, dataLength, 1);
}

/*
 * Hardware-Reset ueber eine eigene Leitung, danach die neun Befehle aus dem
 * Datenblatt.
 */
void driverLCDInit(void)
{
    const unsigned char initCmds[9] = {
        LCD_RESET, LCD_BIAS, ADC_SEL_NORMAL, COMMON_REVERSE, RES_RATIO,
        ELEC_VOL_MODE, ELEC_VOL_VALUE, POWER_CONT, DISPLAY_ON};

    halSetLCDReset(true);       // Reset aktiv (Pegel 0)
    delayMsBlocked(25);         // 25 ms warten
    halSetLCDReset(false);      // Reset loesen
    delayMsBlocked(1);          // Controller kurz anlaufen lassen

    driverLCDWriteCommand(initCmds, 9);
    driverLCDClear();
    while (halUSCIB1Busy());
}

/*
 * Cursor setzen: drei Kommandobytes. Die Spaltenadresse (7 Bit) passt nicht
 * in die vier Wertbits eines Befehls und wird auf zwei Befehle aufgeteilt.
 */
void driverLCDSetPosition(unsigned char page, unsigned char col)
{
    unsigned char pos[3];

    pos[0] = SET_PAGE     + page;           // Seite 0 .. LCD_MAX_ROW
    pos[1] = MSB_COL_ADDR + (col >> 4);     // obere vier Bit der Spalte
    pos[2] = LSB_COL_ADDR + (col & 0x0F);   // untere vier Bit der Spalte

    driverLCDWriteCommand(pos, 3);
}

/*
 * Display loeschen: jede Seite einmal anfahren und mit Nullbytes fuellen.
 */
void driverLCDClear(void)
{
    unsigned char page;

    for (page = 0; page <= LCD_MAX_ROW; page++)
    {
        driverLCDSetPosition(page, 0);
        driverLCDWriteData(emptyPage, LCD_MAX_COLM);
    }
}


/* ########## eigene Arbeit ########## */

/*
 * Text ab (page, col) ausgeben. Je Zeichen sechs Spalten aus der Fonttabelle.
 *  - Zeichen passt nicht mehr in die Zeile -> naechste Seite, Spalte 0
 *  - letzte Seite voll                     -> abbrechen
 *  - Zeichen nicht in der Tabelle (> 127)  -> Ersatzzeichen '?'
 */
void driverLCDWriteText(const char *text, unsigned char textLength, unsigned char page, unsigned char col)
{
    unsigned char n;
    unsigned char c;

    if (page > LCD_MAX_ROW) return;                 // Startposition liegt schon ausserhalb

    driverLCDSetPosition(page, col);

    for (n = 0; n < textLength; n++)
    {
        // passt das naechste Zeichen noch in diese Zeile?
        if ((unsigned int)col + fonts_width_max > LCD_MAX_COLM)
        {
            page++;                                 // naechste Seite
            col = 0;
            if (page > LCD_MAX_ROW) return;         // letzte Seite voll -> abbrechen
            driverLCDSetPosition(page, col);        // Cursor neu setzen
        }

        // char ist vorzeichenbehaftet: ueber (unsigned char) casten, sonst negativer Index
        c = (unsigned char)text[n];
        if (c >= 128) c = '?';                      // nicht in der Tabelle -> Ersatzzeichen

        driverLCDWriteData(font_table[c], fonts_width_max);
        col += fonts_width_max;                     // eigene Position mitzaehlen
    }
}

/*
 * Zahl in Ziffern zerlegen: number % 10 liefert die LETZTE Ziffer.
 * Puffer deshalb von hinten nach vorne fuellen. do-while, damit auch
 * number == 0 eine Ziffer ('0') erzeugt.
 */
void driverLCDWriteUInt(unsigned int number, unsigned char page, unsigned char col)
{
    char buffer[MAX_DIGIT];
    unsigned char pos = MAX_DIGIT;                  // zeigt hinter das letzte Feld

    do
    {
        pos--;
        buffer[pos] = (char)(number % DEZIMAL + '0');
        number /= DEZIMAL;
    } while (number > 0 && pos > 0);

    driverLCDWriteText(&buffer[pos], (unsigned char)(MAX_DIGIT - pos), page, col);
}
