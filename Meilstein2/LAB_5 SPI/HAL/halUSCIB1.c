#include <msp430.h>
#include "halUSCIB1.h"
#include "halUCS.h"
#include "halGPIO.h"


volatile USCIB1_SPICom LCD_Data;

void halUSCIB1Init(void)
{
    unsigned int brScaler = SMCLK_FREQU / SPI_FREQU;

    // Chip Select im Ruhezustand inaktiv (HIGH)
    CS_HIGH;

    // USCI in Software-Reset setzen
    UCB1CTL1 |= UCSWRST;

    // SPI Master, 8 Bit, MSB first, CPOL = 1, CPHA = 0
    UCB1CTL0 = UCCKPH | UCCKPL | UCMSB | UCMST | UCSYNC;

    // SMCLK als Taktquelle auswählen
    UCB1CTL1 = UCSSEL__SMCLK | UCSWRST;

    // SPI-Frequenz einstellen
    UCB1BR0 = brScaler & 0xFF;
    UCB1BR1 = brScaler >> 8;

    // Software-Reset beenden
    UCB1CTL1 &= ~UCSWRST;

    // RX-Interrupt aktivieren
    UCB1IE |= UCRXIE;

    // Anfangszustand: Übertragung ist abgeschlossen
    LCD_Data.Status.B.TxSuc = 1;
    LCD_Data.TxData.cnt = 0;
    LCD_Data.TxData.len = 0;
    LCD_Data.RxData.len = 0;
}

void halUSCIB1Transmit(void)
{

    // TODO: Nichts tun, solange noch eine Übertragung läuft.
       //       Welches Bit zeigt das an?
    if (LCD_Data.Status.B.TxSuc == 0)
    {
        return;
    }

    if (LCD_Data.TxData.len == 0)
    {
        return;
    }

       // TODO: Chip Select aktivieren – Makro aus halGPIO.h

    CS_LOW;

       // TODO: Zähler auf das erste Byte stellen und den
       //       Fertig-Status zurücknehmen
    LCD_Data.TxData.cnt = 0;
    LCD_Data.Status.B.TxSuc = 0;

       // TODO: Erstes Byte aus TxData.Data in UCB1TXBUF schreiben.
       //       Alle weiteren Bytes schreibt die ISR.
       //       TxData.len hat der Aufrufer vorher gesetzt.
    UCB1TXBUF = LCD_Data.TxData.Data[LCD_Data.TxData.cnt];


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
