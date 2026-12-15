#include "driverAktorik.h"
#include "halTimerA1.h"

unsigned int setSteerServo, setThrottle;
extern volatile int speedControllerImpulse;

void driverSetSteering(signed char steerVal)
{
    if (steerVal < -100)
        steerVal = -100;

    if (steerVal > 100)
        steerVal = 100;

    if (steerVal < 0)
    {
        setSteerServo = ST_MIDDLE +
            ((long)steerVal * (ST_MIDDLE - ST_maxLeft)) / 100;
    }
    else
    {
        setSteerServo = ST_MIDDLE +
            ((long)steerVal * (ST_maxRight - ST_MIDDLE)) / 100;
    }

    halTimerA1SetSteering(setSteerServo);
}

void driverSetThrottle(signed char throttleVal)
{
    if (throttleVal < -100)
          throttleVal = -100;

      if (throttleVal > 100)
          throttleVal = 100;

      if (throttleVal < 0)
      {
          setThrottle = MaxRPW +
              ((long)(throttleVal + 100) * (MinRPW - MaxRPW)) / 100;
      }
      else if (throttleVal > 0)
      {
          setThrottle = MinFPW +
              ((long)throttleVal * (MaxFPW - MinFPW)) / 100;
      }
      else
      {
          setThrottle = MaxBreak;
      }

      halTimerA1SetThrottle(setThrottle);
}

void driverSetBreak(signed char motorBreak)
{
    if (motorBreak < 0)
            motorBreak = 0;

        if (motorBreak > 100)
            motorBreak = 100;

        setThrottle = MinRPW +
            ((long)motorBreak * (MaxBreak - MinRPW)) / 100;

        halTimerA1SetThrottle(setThrottle);
}

void driverESCinit(void)
{
    createPulses(MaxRPW, 131);
    createPulses(MinRPW, 131);
    createPulses(MinFPW, 131);
    createPulses(MaxFPW, 131);
    createPulses(MaxBreak, 30);
}

void createPulses(int pwm, int pulseDuration)
{
    halTimerA1SetThrottle(pwm);                        // einmal setzen reicht
    halTimerA1ResetPeriodCnt();
    while(halTimerA1GetPeriodCnt() <= pulseDuration);
}
