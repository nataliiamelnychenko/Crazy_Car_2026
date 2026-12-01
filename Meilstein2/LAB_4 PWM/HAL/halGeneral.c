#include "halGeneral.h"
#include "halWdt.h"
#include "halPMM.h"
#include "halGPIO.h"
#include "halUCS.h"
#include "halTimerB0.h"
#include "halTimerA1.h"
#include "halTimerA0.h"



void halInit(void)
{
    halWdtInit();
    HAL_PMM_Init();
    halGPOInit();
    halUCSInit();
    halTimerB0Init();
    halTimerA1Init();
    halTimerA0Init();

    __enable_interrupt();
}
