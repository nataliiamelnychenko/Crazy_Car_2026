#include <msp430.h>
#include "halWdt.h"

void halWdtInit(void)
{
    WDTCTL = WDTPW | WDTHOLD; // Watchdog ausschalten
}
