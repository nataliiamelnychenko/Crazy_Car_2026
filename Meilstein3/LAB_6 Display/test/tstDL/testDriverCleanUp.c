#include "testDriverCleanUp.h"
#include "driverAktorik.h"
#include "driverCom.h"

// Einheit 6: Spy-Zeiger aus driverLCD.c und Sendepuffer aus driverCom.c
extern void (*driverLCDSpy)(const unsigned char *data, unsigned char dataLength, unsigned char isData);
extern unsigned char comTxFrame[COM_TX_LEN];

/*  tearDown() laeuft nach JEDEM Testfall, auch nach den HAL-Tests.
    Wuerde hier immer Lenkung/Gas gesetzt, stuenden TA1CCR1/2 schon nach dem
    ersten HAL-Test nicht mehr auf 0 - und der HAL-Test "kein Puls nach
    halInit()" schlaegt fehl. Deshalb raeumt dieses Modul Aktorik nur auf,
    solange die DL-Tests laufen (gesetzt in driverInitTest()).             */
static unsigned char driverTestsActive = 0;

void testDriverCleanupEnable(unsigned char enable)
{
    driverTestsActive = enable;
}

void testDriverCleanupAll(void)
{
    unsigned char i;

    // Einheit 6: Display wieder echt ansteuern, Framepuffer leeren.
    // Beides fasst keine Register an und ist deshalb immer erlaubt.
    // (Der UART-Empfangszustand wird in testHalCleanUp.c zurueckgesetzt.)
    driverLCDSpy = 0;
    for (i = 0; i < COM_TX_LEN; i++) comTxFrame[i] = 0;

    if (!driverTestsActive) return;

    driverSetSteering(0);
    driverSetThrottle(0);
}
