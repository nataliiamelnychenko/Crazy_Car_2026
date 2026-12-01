#ifndef HALTIMERB0_H
#define HALTIMERB0_H

#include "halUCS.h"

#define BACKLIGHT_FREQU 2
#define TIMERB0_ISR_FREQU (2 * BACKLIGHT_FREQU)
#define TimerB0SetDesTime ((SMCLK_FREQU / (4 * 5 * TIMERB0_ISR_FREQU)) - 1)   // 31249, fuer testHalTimerB0

// Feldmasken wie im Lab_3-Header (fuer testHalTimerB0)
#ifndef TBSSEL
#define TBSSEL              TBSSEL_3
#endif
#ifndef MC
#define MC                  MC_3
#endif
#ifndef ID
#define ID                  ID_3
#endif
#ifndef TBIDEX
#define TBIDEX              TBIDEX_7
#endif

void halTimerB0Init(void);

#endif
