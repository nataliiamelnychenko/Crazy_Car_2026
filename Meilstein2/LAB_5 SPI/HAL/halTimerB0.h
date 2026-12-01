#ifndef HALTIMERB0_H
#define HALTIMERB0_H

#include "halUCS.h"

#define BACKLIGHT_FREQU 2
#define TIMERB0_ISR_FREQU (2 * BACKLIGHT_FREQU)
#define TIMERB0_PERIOD    ((SMCLK_FREQU / (4 * 5 * TIMERB0_ISR_FREQU)) - 1)   // 31249, /4 (ID) /5 (TBIDEX)

void halTimerB0Init(void);

#endif
