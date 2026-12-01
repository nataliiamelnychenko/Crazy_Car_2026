#ifndef HALTIMERA0_H_
#define HALTIMERA0_H_

#include "halUCS.h"

#define RPM_TIMER_DIVIDER  64UL                                   // ID__8 * TAIDEX_7 (/8)
#define RPM_TIMER_FREQU    (SMCLK_FREQU / RPM_TIMER_DIVIDER)      // 39062 Hz
#define RPM_WINDOW_MS      100UL                                  // Messfenster
#define RPM_WINDOW_TICKS   ((RPM_TIMER_FREQU * RPM_WINDOW_MS) / 1000UL - 1)   // 3905

void halTimerA0Init(void);

unsigned int halTimerA0GetEdgeCount(void);
unsigned long halTimerA0GetTotalEdgeCount(void);

#endif /* HALTIMERA0_H_ */
