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
 * Telemetrie (Frame zum PC, 4 Werte):
 *   Wert 0  ToF links  in mm
 *   Wert 1  ToF Mitte  in mm
 *   Wert 2  ToF rechts in mm
 *   Wert 3  Batteriespannung in mV
 */
#define CMD_STEERING    1
#define CMD_TESTVALUES  2

#define TEAM_NAME       "Crazy Car 2026"    // hier euren Teamnamen eintragen
#define VALUE_COL       42                  // Spalte, ab der die Zahlen stehen (7 Zeichen * 6)

/*
 * Global (nicht lokal in main), damit sie im CCS-Expressions-Fenster mit
 * "Continuous Refresh" bei laufendem Programm sichtbar sind.
 */
unsigned int  tofDistLeft  = 0;     // mm, nur bei Rueckgabe 0 aktualisiert
unsigned int  tofDistMid   = 0;
unsigned int  tofDistRight = 0;
unsigned int  tofIdLeft, tofIdMid, tofIdRight;      // Lebenszeichen: muss TOF_SENSOR_ID sein
unsigned int  batteryMv    = 0;

static const char blank[] = "     ";

static void showNumber(unsigned int value, unsigned char page)
{
    driverLCDWriteText(blank, sizeof(blank) - 1, page, VALUE_COL);
    driverLCDWriteUInt(value, page, VALUE_COL);
}

/* Rueckgabewert von driverTofGetDistance() auswerten:
   0 = neuer gueltiger Wert -> uebernehmen
   1 = noch nicht fertig    -> alten Wert behalten
   2 = ungueltig            -> alten Wert behalten, NICHT ueberschreiben */
static void updateTof(unsigned char addr, unsigned int *dist)
{
    unsigned int fresh;

    if (driverTofGetDistance(addr, &fresh) == 0)
    {
        *dist = fresh;
    }
}

void main(void)
{
    unsigned char cmd = 0;
    unsigned int  val = 0;
    signed char   steering = 0;
    unsigned char useTestVals = 0;
    unsigned int  tele[COM_TX_VAL_COUNT];
    unsigned char i;

    halInit();              // ... startet TB0.1 -> ADC12 -> DMA

#ifdef RUN_TESTS
    halInitTest();
    driverInitTest();
#endif

    driverInit();           // ... LCD, Com, ToF-Adressvergabe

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
    driverLCDWriteText("Sharp R", 7, 5, 0);
    driverLCDWriteText("Sharp L", 7, 6, 0);
    driverLCDWriteText("Sharp F", 7, 7, 0);

    // Sensoren, die bei der Adressvergabe ausgefallen sind, kennzeichnen
    if (driverTofGetStatus(TOF_LEFT))  driverLCDWriteText("ERR", 3, 2, 100);
    if (driverTofGetStatus(TOF_MID))   driverLCDWriteText("ERR", 3, 3, 100);
    if (driverTofGetStatus(TOF_RIGHT)) driverLCDWriteText("ERR", 3, 4, 100);

    while (1)
    {
        /* 1. Messwerte holen - der ADC laeuft per DMA im Hintergrund */
        if (!driverTofGetStatus(TOF_LEFT))  updateTof(TOF_ADDR_LEFT,  &tofDistLeft);
        if (!driverTofGetStatus(TOF_MID))   updateTof(TOF_ADDR_MID,   &tofDistMid);
        if (!driverTofGetStatus(TOF_RIGHT)) updateTof(TOF_ADDR_RIGHT, &tofDistRight);
        batteryMv = driverSensorsGetBatteryMv();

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

        /* 3. anzeigen */
        showNumber(batteryMv, 1);
        driverLCDWriteText(driverSensorsBatteryLow() ? "LOW" : "   ", 3, 1, 100);
        showNumber(tofDistLeft, 2);
        showNumber(tofDistMid, 3);
        showNumber(tofDistRight, 4);
        showNumber(halADC12GetValue(ADC_CH_DIST_RIGHT), 5);     // Sharp: nur Rohwert,
        showNumber(halADC12GetValue(ADC_CH_DIST_LEFT), 6);      // keine Formel moeglich
        showNumber(halADC12GetValue(ADC_CH_DIST_FRONT), 7);

        /* 4. senden */
        if (useTestVals)
        {
            for (i = 0; i < COM_TX_VAL_COUNT; i++) tele[i] = comTestVals[i];
        }
        else
        {
            tele[0] = tofDistLeft;
            tele[1] = tofDistMid;
            tele[2] = tofDistRight;
            tele[3] = batteryMv;
        }
        driverComSend(tele);

        delayMsBlocked(100);
    }
}
