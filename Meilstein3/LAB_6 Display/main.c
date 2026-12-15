#include <msp430.h>
#include "halGeneral.h"
#include "halGPIO.h"
#include "halUCS.h"
#include "driverGeneral.h"
#include "driverAktorik.h"
#include "driverSensors.h"
#include "driverLCD.h"
#include "driverCom.h"
#include "halTimerA0.h"

// Tests: VOR dem ersten Lauf den ESC ausschalten (DL-Tests setzen kurz Vollgas als Pulsbreite).
// Zum Testen einkommentieren, fuer den Normalbetrieb auskommentiert lassen.
//#define RUN_TESTS

#ifdef RUN_TESTS
#include "testHalGeneral.h"
#include "testDriverGeneral.h"
#endif

/*
 * Kommandotabelle (Frame vom PC: 'H','S', cmd, valHigh, valLow, 'E','H')
 * Muss gleich auf der Gegenstelle am PC stehen.
 *
 *   cmd 1  Lenkung setzen, value = -100 .. +100 (als 16-Bit-Muster, z. B. -50 = 0xFFCE)
 *   cmd 2  Telemetrie umschalten: value 1 = fester Testsatz, value 0 = echte Messwerte
 *
 * Telemetrie (Frame zum PC, COM_TX_VAL_COUNT = 4 Werte):
 *   Wert 0  Geschwindigkeit in mm/s (Drehzahlmessung Einheit 4)
 *   Wert 1  Flanken im letzten 100-ms-Fenster
 *   Wert 2  zuletzt gesetzter Lenkwert (-100 .. 100, als 16-Bit-Muster -> am PC SIGNED)
 *   Wert 3  zuletzt empfangenes Kommando
 */
#define CMD_STEERING    1
#define CMD_TESTVALUES  2

#define TEAM_NAME       "Crazy Car 2026"    // hier euren Teamnamen eintragen

static const char blank[] = "     ";         // 5 Leerzeichen: alte Ziffern loeschen

/* Zahl an fester Stelle ausgeben: erst 5 Stellen leeren, dann schreiben.
   Sonst bleibt beim Wechsel von 100 auf 99 die alte "0" stehen. */
static void showNumber(unsigned int value, unsigned char page, unsigned char col)
{
    driverLCDWriteText(blank, sizeof(blank) - 1, page, col);
    driverLCDWriteUInt(value, page, col);
}

void main(void)
{
    unsigned char cmd = 0;                  // zuletzt empfangene Kommandonummer
    unsigned int  val = 0;                  // zuletzt empfangener Wert
    unsigned int  rxCount = 0;              // Anzahl gueltig empfangener Frames
    signed char   steering = 0;             // zuletzt gesetzter Lenkwert
    unsigned char useTestVals = 1;          // zuerst Testsatz: 0, 4095, 65535, -40
    unsigned int  tele[COM_TX_VAL_COUNT];   // die Werte, die an den PC gehen
    unsigned char i;

    halInit();

#ifdef RUN_TESTS
    halInitTest();          // direkt nach halInit(): PWM-Kanaele muessen noch auf 0 stehen
    driverInitTest();
#endif

    driverInit();           // ... ruft driverLCDInit() und driverComInit() auf

    // Startbildschirm: Teamname und eine Zahl
    driverLCDWriteText(TEAM_NAME, sizeof(TEAM_NAME) - 1, 0, 0);
    driverLCDWriteText("cmd:", 4, 2, 0);
    driverLCDWriteText("val:", 4, 3, 0);
    driverLCDWriteText("rx :", 4, 4, 0);
    driverLCDWriteText("v  :", 4, 5, 0);
    driverLCDWriteText("mm/s", 4, 5, 60);
    showNumber(2026, 7, 0);

    while (1)
    {
        /* 1. empfangen - kostet nichts, wenn kein Frame da ist */
        if (driverComReceive(&cmd, &val))
        {
            rxCount++;                      // sichtbar machen: Zaehler auf dem Display

            switch (cmd)
            {
                case CMD_STEERING:
                {
                    int s = (int)val;       // 16-Bit-Muster -> wieder vorzeichenbehaftet
                    if (s > 100)  s = 100;
                    if (s < -100) s = -100;
                    steering = (signed char)s;
                    driverSetSteering(steering);
                    break;
                }
                case CMD_TESTVALUES:
                    useTestVals = (val != 0);
                    break;
                default:
                    break;                  // unbekanntes Kommando: ignorieren
            }
        }

        /* 2. anzeigen */
        showNumber(cmd, 2, 30);
        showNumber(val, 3, 30);
        showNumber(rxCount, 4, 30);
        showNumber((unsigned int)driverSensorsGetSpeed(), 5, 30);

        /* 3. senden - zyklisch */
        if (useTestVals)
        {
            for (i = 0; i < COM_TX_VAL_COUNT; i++) tele[i] = comTestVals[i];
        }
        else
        {
            tele[0] = (unsigned int)driverSensorsGetSpeed();
            tele[1] = halTimerA0GetEdgeCount();
            tele[2] = (unsigned int)(int)steering;      // negativ -> Zweierkomplement
            tele[3] = cmd;
        }
        driverComSend(tele);

        /* Senden auf Knopfdruck (Ereignis): START-Taste schickt sofort einen Frame */
        if (CCButton.active && CCButton.button == START_BUTTON)
        {
            CCButton.active = 0;
            while (!driverComSend(tele));   // warten, bis der vorige Frame raus ist (~2 ms)
        }

        delayMsBlocked(100);                // rund zehn Frames je Sekunde
    }
}
