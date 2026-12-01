#ifndef HALTIMERA1_H_
#define HALTIMERA1_H_

#define TIMERA1_PWM_FREQU 60



void halTimerA1Init(void);

void halTimerA1SetSteering(unsigned int pulseWidth);
void halTimerA1SetThrottle(unsigned int pulseWidth);

void halTimerA1ResetPeriodCnt(void);
unsigned int halTimerA1GetPeriodCnt(void);

#endif /* HALTIMERA1_H_ */
