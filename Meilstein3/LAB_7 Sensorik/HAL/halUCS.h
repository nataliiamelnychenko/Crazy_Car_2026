#ifndef HALUCS_H
#define HALUCS_H

#define XTAL_FREQU   20000000
#define MCLK_FREQU   20000000
#define SMCLK_FREQU   2500000

void halUCSInit(void);
void delayMsBlocked(unsigned int ms);    // blockierendes Warten, ab Einheit 6 im LCD-Init gebraucht

#endif
