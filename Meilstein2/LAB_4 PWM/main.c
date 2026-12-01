#include <msp430.h>
#include "halGeneral.h"
#include "halGPIO.h"
#include "halTimerA1.h"
#include "driverGeneral.h"
#include "driverAktorik.h"


void main(void)
{
    P8DIR |= LCD_BL;

    halInit();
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
