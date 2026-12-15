#ifndef HAL_HALUSCIB1_H_
#define HAL_HALUSCIB1_H_

#define SPI_FREQU 100000

// Taktphase fuer das Display (Versuch, Einheit 6):
// Der ST7565 uebernimmt SI laut Datenblatt an der STEIGENDEN SCL-Flanke.
// Bei CPOL = 1 (UCCKPL) ist das die zweite Flanke -> UCCKPH = 0.
// Kurs-Vorgabe war UCCKPH; zum Zuruecksetzen hier "UCCKPH" statt "0" eintragen.
#define LCD_SPI_CKPH    0

typedef struct {
    union {
        unsigned char R;
        struct {
            unsigned char TxSuc:1;      // 1 = Uebertragung abgeschlossen
            unsigned char dummy:7;
        } B;
    } Status;

    struct {
        unsigned char len;              // Anzahl zu uebertragender Bytes
        unsigned char cnt;              // aktueller Index
        unsigned char Data[256];        // Tx-Array
    } TxData;

    struct {
        unsigned char len;              // Anzahl empfangener Bytes
        unsigned char Data;             // zuletzt empfangenes Byte
    } RxData;

} USCIB1_SPICom;

extern volatile USCIB1_SPICom LCD_Data;

void halUSCIB1Init(void);
void halUSCIB1Transmit(const unsigned char *data, unsigned char len);   // kopiert und stoesst an
unsigned char halUSCIB1Busy(void);     // 1 = Uebertragung laeuft

#endif /* HAL_HALUSCIB1_H_ */
