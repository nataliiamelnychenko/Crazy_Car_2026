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


void halInit(void)
{
    halWdtInit();
    HAL_PMM_Init();
    halGPOInit();
    halUCSInit();

    halUSCIA0Init(UART_BAUDRATE);   // UART
    halUSCIB0Init(I2C_FREQU);       // I2C: 100 kHz

    halUSCIB1Init();
    halTimerB0Init();
    halTimerA1Init();
    halTimerA0Init();

    __enable_interrupt();
}
