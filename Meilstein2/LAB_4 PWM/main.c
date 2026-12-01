#include <msp430.h>
#include "halGeneral.h"
#include "halGPIO.h"
#include "halTimerA1.h"
#include "driverGeneral.h"
#include "driverAktorik.h"

// Tests: VOR dem ersten Lauf den ESC ausschalten (DL-Tests setzen kurz Vollgas als Pulsbreite).
// Fuer den Normalbetrieb auskommentieren.
#define RUN_TESTS

#ifdef RUN_TESTS
#include "testHalGeneral.h"
#include "testDriverGeneral.h"
#endif


void main(void)
{
    P8DIR |= LCD_BL;

    halInit();

#ifdef RUN_TESTS
    halInitTest();          // direkt nach halInit(): PWM-Kanaele muessen noch auf 0 stehen
    driverInitTest();
#endif
    driverInit();


    //driverSetSteering(-100);  // Ganz links: 2900
    //driverSetSteering(0);     // Geradeaus: 3400
    //driverSetSteering(100);   // Ganz rechts: 4100

    //driverSetThrottle(-100); //2500
    //driverSetThrottle(-50);  //3750
    //driverSetThrottle(0);    //6250
    //driverSetThrottle(50);   //8750
    // driverSetThrottle(100);  //10000

      driverSetBreak(50);

    while (1)
    {

    }
}
