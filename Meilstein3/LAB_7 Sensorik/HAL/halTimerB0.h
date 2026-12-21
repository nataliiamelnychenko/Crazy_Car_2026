#ifndef HALTIMERB0_H
#define HALTIMERB0_H

#include "halUCS.h"

/*
 * Einheit 7: TimerB0 ist der Ausloeser fuer den ADC12.
 *
 *   Takt:     SMCLK 2 500 000 Hz / 8 (ID_3) / 8 (TBIDEX_7) = 39 062 Hz
 *   Periode:  39 062 Hz / 120 Hz = 325 Ticks  ->  TB0CCR0 = 325 - 1 = 324
 *             (Up-Mode zaehlt 0..CCR0, also CCR0 + 1 Ticks je Periode)
 *   Ergebnis: 39 062 / 325 = 120,2 Hz, Periode 8,32 ms
 *
 *   TB0.1 im OUTMOD_7 (Reset/Set): bei CCR1 -> 0, bei CCR0 -> 1.
 *   Pro Periode genau eine steigende Flanke - die startet die ADC-Sequenz.
 *   CCR1 muss kleiner als CCR0 sein, sonst wird CCR1 nie erreicht und es
 *   entsteht keine Flanke.
 */
#define TIMERB0_DIVIDER         64UL                                // ID_3 (/8) * TBIDEX_7 (/8)
#define TIMERB0_CLK_FREQU       (SMCLK_FREQU / TIMERB0_DIVIDER)     // 39062 Hz
#define ADC_TRIGGER_FREQU       120UL                               // Hz
#define TB0_ADC_CCR0            ((TIMERB0_CLK_FREQU / ADC_TRIGGER_FREQU) - 1)   // 324 -> 120,2 Hz
#define TB0_ADC_CCR1            1                                   // eine Flanke kurz nach Periodenbeginn, < TB0CCR0

// Feldmasken (fuer testHalTimerB0)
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
#ifndef OUTMOD
#define OUTMOD              OUTMOD_7
#endif

void halTimerB0Init(void);

#endif
