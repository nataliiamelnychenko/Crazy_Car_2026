#ifndef HALGPIO_H
#define HALGPIO_H
#include <msp430.h>

#define LCD_BL BIT0

// ##### Port 1 #####
#define RPM_SENSOR       BIT3    // P1.3, TA0.2 (halTimerA0)
#define START_BUTTON     BIT6    // P1.6
#define STOP_BUTTON      BIT7    // P1.7

typedef struct {
    unsigned char active;        // 1 = Taste gedrueckt, noch nicht abgeholt
    unsigned char button;        // START_BUTTON / STOP_BUTTON
} ButtonCom;

extern volatile ButtonCom CCButton;

void halGPOInit(void);

#endif
