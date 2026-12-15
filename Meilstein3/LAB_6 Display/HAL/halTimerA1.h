#ifndef HALTIMERA1_H_
#define HALTIMERA1_H_

#include "halUCS.h"

#define TIMERA1_PWM_FREQU 60
#define TIMERA1_PERIOD    ((SMCLK_FREQU / TIMERA1_PWM_FREQU) - 1)   // 41665 bei 2,5 MHz



void halTimerA1Init(void);

void halTimerA1SetSteering(unsigned int pulseWidth);
void halTimerA1SetThrottle(unsigned int pulseWidth);

void halTimerA1ResetPeriodCnt(void);
unsigned int halTimerA1GetPeriodCnt(void);

#endif /* HALTIMERA1_H_ */
