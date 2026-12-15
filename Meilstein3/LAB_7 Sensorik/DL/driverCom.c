/*
 * driverCom.c
 *
 * Einheit 6: TODO 1-4 umgesetzt.
 *
 * Dieses Modul kennt nur noch halCom...() - welches UART-Modul sich dahinter
 * verbirgt, entscheidet COM_USE_BT in driverCom.h. Schreiben Sie hier deshalb
 * nirgends halUSCIA0... oder halUSCIA1... hin, sonst ist die Umschaltung hin.
 */

#include "driverCom.h"
#include "halUSCIA0.h"
#include "halUSCIA1.h"   // beide einbinden, die Auswahl macht COM_USE_BT

const unsigned char comSyncHost[2] = {COM_HOST_START_1, COM_HOST_START_2};    // Frameanfang vom Host
unsigned char comTxFrame[COM_TX_LEN];               // wird vom HAL per Zeiger gesendet

/*
 * Fester Satz als moegliche Testwerte. Vier Faelle, die jeweils etwas anderes pruefen:
 *
 *       0      Randfall, beide Bytes null
 *    4095      braucht beide Bytes; bei vertauschter Reihenfolge
 *              erscheint am PC 65295 statt 4095
 *   65535      Maximalwert, alle 16 Bit gesetzt
 *     -40      negativ. Uebertragen wird das 16-Bit-Muster, also 65496.
 *              Dass -40 gemeint ist, weiss nur, wer den Wert auswertet.
 */
const unsigned int comTestVals[COM_TEST_COUNT] =
{
    0u,
    4095u,
    65535u,
    (unsigned int)(-40)
};


/* ########## vorgegeben ########## */

void driverComInit(void)
{
    halComInit(COM_BAUDRATE);
    halComStart(comSyncHost, 2, COM_RX_LEN);        // ab jetzt sucht der HAL nach 'H','S'
}


/* ########## Ihre Arbeit ########## */

unsigned char driverComSend(const unsigned int *values)
{
    unsigned char i, n = 0;

    // TODO 1: Laeuft noch eine Uebertragung? -> 0 zurueckgeben, nichts tun.
    //         halComSend() merkt sich den Zeiger auf comTxFrame, nicht den
    //         Inhalt - wer waehrend des Sendens hineinschreibt, verschickt Bruch.
    if (halComTxBusy()) return 0;

    comTxFrame[n++] = COM_CAR_START_1;              // Car
    comTxFrame[n++] = COM_CAR_START_2;              // Start

    for (i = 0; i < COM_TX_VAL_COUNT; i++)
    {
        // TODO 2: Jeden Wert in zwei Bytes zerlegen, hoeherwertiges zuerst
        //         (Big Endian). Beispiel 4095 = 0x0FFF -> 0x0F, 0xFF.
        comTxFrame[n++] = (unsigned char)(values[i] >> 8);      // High-Byte
        comTxFrame[n++] = (unsigned char)(values[i] & 0xFF);    // Low-Byte
    }

    comTxFrame[n++] = COM_CAR_END_1;                // End
    comTxFrame[n++] = COM_CAR_END_2;                // Car

    return halComSend(comTxFrame, n);               // n ist jetzt COM_TX_LEN
}


unsigned char driverComReceive(unsigned char *cmd, unsigned int *value)
{
    unsigned char frame[COM_RX_LEN];

    if (halComGetFrame(frame) == 0) return 0;       // kein vollstaendiger Frame da

    // TODO 3: Frameende pruefen. Passt es nicht: 0 zurueckgeben und
    //         *cmd / *value NICHT anfassen - der Aufrufer behaelt seinen
    //         letzten gueltigen Wert.
    if (frame[COM_RX_END_1] != COM_HOST_END_1 ||
        frame[COM_RX_END_2] != COM_HOST_END_2)
    {
        return 0;
    }

    // TODO 4: cmd und value auspacken - gleiche Reihenfolge wie beim Senden
    *cmd   = frame[COM_RX_CMD];
    *value = ((unsigned int)frame[COM_RX_VAL_HIGH] << 8) | frame[COM_RX_VAL_LOW];

    return 1;
}

