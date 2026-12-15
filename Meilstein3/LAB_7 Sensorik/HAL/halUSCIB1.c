#include <msp430.h>
#include "halUSCIB1.h"
#include "halUCS.h"
#include "halGPIO.h"


volatile USCIB1_SPICom LCD_Data;

void halUSCIB1Init(void)
{
    unsigned int brScaler = SMCLK_FREQU / SPI_FREQU;

    // USCI in Software-Reset setzen
    UCB1CTL1 |= UCSWRST;

    // SPI Master, 8 Bit, MSB first, CPOL = 1, Phase siehe LCD_SPI_CKPH (halUSCIB1.h)
    UCB1CTL0 = LCD_SPI_CKPH | UCCKPL | UCMSB | UCMST | UCSYNC;

    // SMCLK als Taktquelle auswaehlen
    UCB1CTL1 = UCSSEL__SMCLK | UCSWRST;

    // SPI-Frequenz einstellen
    UCB1BR0 = brScaler & 0xFF;
    UCB1BR1 = brScaler >> 8;

    // Software-Reset beenden
    UCB1CTL1 &= ~UCSWRST;

    // RX-Interrupt aktivieren
    UCB1IE |= UCRXIE;

    // Anfangszustand: Uebertragung ist abgeschlossen
    LCD_Data.Status.B.TxSuc = 1;
    LCD_Data.TxData.cnt = 0;
    LCD_Data.TxData.len = 0;
    LCD_Data.RxData.len = 0;
}

/*
 * Einheit 6: Die Funktion bekommt die Bytes jetzt uebergeben und fuellt den
 * Sendepuffer selbst. Der Driver Layer muss die Struktur LCD_Data damit
 * nicht mehr kennen. Auf das Ende der vorigen Uebertragung wartet der
 * Aufrufer (driverLCDSend) ueber halUSCIB1Busy().
 */
void halUSCIB1Transmit(const unsigned char *data, unsigned char len)
{
    unsigned char i;

    // TODO 1: nichts zu senden -> zurueck, ohne etwas anzufassen
    if (len == 0)
    {
        return;
    }

    // TODO 2: uebergebene Bytes in den Sendepuffer der Struktur kopieren
    for (i = 0; i < len; i++)
    {
        LCD_Data.TxData.Data[i] = data[i];
    }

    // TODO 3: len und cnt setzen, Fertig-Status zuruecknehmen
    LCD_Data.TxData.len = len;
    LCD_Data.TxData.cnt = 0;
    LCD_Data.Status.B.TxSuc = 0;

    // TODO 4: Chip Select aktivieren, erstes Byte senden - den Rest schiebt die ISR nach
    CS_LOW;
    UCB1TXBUF = LCD_Data.TxData.Data[0];
}

unsigned char halUSCIB1Busy(void)
{
    return (LCD_Data.Status.B.TxSuc == 0) ? 1 : 0;
}

#pragma vector = USCI_B1_VECTOR
__interrupt void usciB1Isr(void)
{
    switch (UCB1IV)
    {
        case USCI_UCRXIFG:
            CS_HIGH;
            LCD_Data.RxData.Data = UCB1RXBUF;
            LCD_Data.TxData.cnt++;
            if (LCD_Data.TxData.cnt >= LCD_Data.TxData.len)
            {
                LCD_Data.Status.B.TxSuc = 1;
                LCD_Data.TxData.cnt = 0;
            }
            else
            {
                CS_LOW;
                UCB1TXBUF = LCD_Data.TxData.Data[LCD_Data.TxData.cnt];
            }
            break;

        default:
            break;
    }
}
