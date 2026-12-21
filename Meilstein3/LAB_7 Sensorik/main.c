#include <msp430.h>
#include "halGeneral.h"
#include "halGPIO.h"
#include "halUCS.h"
#include "halADC12.h"
#include "driverGeneral.h"
#include "driverAktorik.h"
#include "driverSensors.h"
#include "driverLCD.h"
#include "driverCom.h"
#include "driverTof.h"

// Tests: VOR dem ersten Lauf den ESC ausschalten (DL-Tests setzen kurz Vollgas als Pulsbreite).
// Zum Testen einkommentieren, fuer den Normalbetrieb auskommentiert lassen.
//#define RUN_TESTS

#ifdef RUN_TESTS
#include "testHalGeneral.h"
#include "testDriverGeneral.h"
#endif

/*
 * Kommandotabelle (Frame vom PC: 'H','S', cmd, valHigh, valLow, 'E','H')
 *   cmd 1  Lenkung setzen, value = -100 .. +100
 *   cmd 2  Telemetrie umschalten: 1 = fester Testsatz, 0 = Messwerte
 *
 * Telemetrie (Frame zum PC, 4 Werte) - wie im Kapitel 7 vorgegeben:
 *   Wert 0  IR1 (A0, rechts) in mm
 *   Wert 1  IR2 (A1, links)  in mm
 *   Wert 2  IR3 (A2, vorne)  in mm
 *   Wert 3  Batteriespannung in mV
 */
#define CMD_STEERING    1
#define CMD_TESTVALUES  2

#define TEAM_NAME       "Crazy Car 2026"    // hier euren Teamnamen eintragen
#define VALUE_COL       42                  // Spalte, ab der die Zahlen stehen (7 Zeichen * 6)
#define DISPLAY_EVERY   12                  // Display nur jeden 12. Durchlauf (ca. 4 x je Sekunde),
                                            // sonst flackern die Zahlen zu schnell zum Ablesen

/*
 * Global (nicht lokal in main), damit sie im CCS-Expressions-Fenster mit
 * "Continuous Refresh" bei laufendem Programm sichtbar sind.
 */
SensorData    sens;                                 // Einheit 7: alle Messwerte, nur noch hieraus lesen
unsigned int  tofIdLeft, tofIdMid, tofIdRight;      // Lebenszeichen: muss TOF_SENSOR_ID (0xEACC) sein

static const char blank[] = "     ";

static void showNumber(unsigned int value, unsigned char page)
{
    driverLCDWriteText(blank, sizeof(blank) - 1, page, VALUE_COL);
    driverLCDWriteUInt(value, page, VALUE_COL);
}

void main(void)
{
    unsigned char cmd = 0;
    unsigned int  val = 0;
    signed char   steering = 0;
    unsigned char useTestVals = 0;
    unsigned int  tele[COM_TX_VAL_COUNT];
    unsigned char i;
    unsigned char displayCount = 0;

    halInit();              // ... startet TB0.1 -> ADC12 -> DMA

#ifdef RUN_TESTS
    halInitTest();
    driverInitTest();
#endif

    driverInit();           // ... LCD, Com, ToF-Adressvergabe

    P8OUT |= LCD_BL;        // Hintergrundbeleuchtung dauerhaft an (das Blinken aus Einheit 3 ist weg)

    // Lebenszeichen der ToF-Sensoren einmal abfragen (im Debugger ansehen)
    driverTofGetSensorId(TOF_ADDR_LEFT,  &tofIdLeft);
    driverTofGetSensorId(TOF_ADDR_MID,   &tofIdMid);
    driverTofGetSensorId(TOF_ADDR_RIGHT, &tofIdRight);

    // Startbildschirm
    driverLCDWriteText(TEAM_NAME, sizeof(TEAM_NAME) - 1, 0, 0);
    driverLCDWriteText("Bat mV", 6, 1, 0);
    driverLCDWriteText("ToF  L", 6, 2, 0);
    driverLCDWriteText("ToF  M", 6, 3, 0);
    driverLCDWriteText("ToF  R", 6, 4, 0);
    driverLCDWriteText("IR R mm", 7, 5, 0);
    driverLCDWriteText("IR L mm", 7, 6, 0);
    driverLCDWriteText("IR F mm", 7, 7, 0);

    // Sensoren, die bei der Adressvergabe ausgefallen sind, kennzeichnen
    if (driverTofGetStatus(TOF_LEFT))  driverLCDWriteText("ERR", 3, 2, 100);
    if (driverTofGetStatus(TOF_MID))   driverLCDWriteText("ERR", 3, 3, 100);
    if (driverTofGetStatus(TOF_RIGHT)) driverLCDWriteText("ERR", 3, 4, 100);

    while (1)
    {
        /* 1. Messwerte holen - ab hier nur noch sens verwenden */
#if MEAS_POINT == 2
        MEAS_PIN_HIGH;      // Analog Discovery: Pulsbreite = Abfragedauer
#endif
        sens = driverSensorsFetch();
#if MEAS_POINT == 2
        MEAS_PIN_LOW;
#endif

        /* 2. Kommandos vom PC */
        if (driverComReceive(&cmd, &val))
        {
            if (cmd == CMD_STEERING)
            {
                int s = (int)val;
                if (s > 100)  s = 100;
                if (s < -100) s = -100;
                steering = (signed char)s;
                driverSetSteering(steering);
            }
            else if (cmd == CMD_TESTVALUES)
            {
                useTestVals = (val != 0);
            }
        }

        /* 3. anzeigen - nicht bei jedem Durchlauf, damit man die Zahlen lesen kann */
        if (++displayCount >= DISPLAY_EVERY)
        {
            displayCount = 0;
            showNumber(sens.uBatMv, 1);
            driverLCDWriteText(driverSensorsBatteryLow() ? "LOW" : "   ", 3, 1, 100);
            showNumber(sens.tofLeft, 2);
            showNumber(sens.tofMid, 3);
            showNumber(sens.tofRight, 4);
            showNumber(sens.ir1, 5);
            showNumber(sens.ir2, 6);
            showNumber(sens.ir3, 7);
        }

        /* 4. senden */
        if (useTestVals)
        {
            for (i = 0; i < COM_TX_VAL_COUNT; i++) tele[i] = comTestVals[i];
        }
        else
        {
            tele[0] = sens.ir1;
            tele[1] = sens.ir2;
            tele[2] = sens.ir3;
            tele[3] = sens.uBatMv;
        }
        driverComSend(tele);

        delayMsBlocked(FETCH_PERIOD_MS);    // 17 ms - plus die Laufzeit der Schleife selbst!
    }
}
