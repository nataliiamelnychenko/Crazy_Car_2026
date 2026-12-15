#include "halGeneral.h"
#include "halWdt.h"
#include "halPMM.h"
#include "halGPIO.h"
#include "halUCS.h"
#include "halTimerB0.h"
#include "halTimerA1.h"
#include "halTimerA0.h"
#include "halUSCIA0.h"
#include "halSharedUART.h"
#include "halUSCIB0.h"
#include "halUSCIB1.h"
#include "halADC12.h"
#include "halDMA.h"

// Einheit 7: Vertrag zwischen ADC, DMA und Driver Layer. volatile - die DMA-ISR schreibt darauf.
volatile ADC12Com sensor_Data;


void halInit(void)
{
    halWdtInit();
    HAL_PMM_Init();
    halGPOInit();
    halUCSInit();

    // UART: Initialisierung ist ab Einheit 6 in driverComInit() (Baudrate kommt aus driverCom.h)
    halUSCIB0Init(I2C_FREQU);       // I2C: 100 kHz

    halUSCIB1Init();
    halTimerB0Init();
    halADC12Init();                 // Einheit 7: nach TimerB0 (Ausloeser TB0.1)
    halDMAInit();                   // Einheit 7: nach ADC12 (Quelle ADC12MEM0)
    halTimerA1Init();
    halTimerA0Init();

    __enable_interrupt();
}
