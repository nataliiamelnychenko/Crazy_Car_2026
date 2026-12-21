#ifndef DRIVERSENSORS_H_
#define DRIVERSENSORS_H_

#include "driverSensorsLUT.h"       // Einheit 7: Kennlinien der Sharp-Sensoren

/*
 * Driver Layer der Sensorik: rechnet Rohwerte in physikalische Groessen um.
 * Hier endet die Welt der Zahlen ohne Einheit.
 */

// ##### Drehzahl (Einheit 4) #####
// Gemessen (Meilstein2/Drehzahmessung.pdf): 10 Radumdrehungen = 214 Flanken,
// Radumfang 2 * pi * 35 mm = 219,8 mm  ->  219,8 / 21,4 = 10,27 mm je Flanke.
// In Mikrometern, damit die Nachkommastellen nicht verloren gehen.
#define DISTANCE_PER_EDGE_UM 10270UL

// ##### Batterie (Einheit 7) #####
/*
 * Spannungsteiler der Batteriemessung (Pin A3):
 *       VBAT = U_ADC * (R1 + R2) / R2
 */
#define VBAT_DIVIDER_NUM    153     // R1 + R2 = 120k + 33k (Schaltplan Blatt 2)
#define VBAT_DIVIDER_DEN    33      // R2 = 33k  -> Vollausschlag 2,5 V * 153/33 = 11,59 V
// Grenze: 4095 * 2500 * VBAT_DIVIDER_NUM muss in 32 Bit passen -> NUM hoechstens ca. 400

#define VBAT_WARN_MV        6600    // darunter: Akku leer, Fahrbetrieb einstellen

// ##### Alle Messwerte (Einheit 7) #####
#define FETCH_PERIOD_MS     17      // 60 Hz, Takt des Fahralgorithmus ab Einheit 8

typedef struct {
    unsigned int ir1, ir2, ir3;             // mm  (IR1 = A0 rechts, IR2 = A1 links, IR3 = A2 vorne)
    unsigned int tofLeft, tofMid, tofRight; // mm
    unsigned int uBatMv;                    // mV
    unsigned int speed;                     // mm/s, Einheit 4
} SensorData;

// ##### Funktionen #####
void driverSensorsInit(void);

unsigned long driverSensorsGetSpeed(void);          // mm/s
unsigned long driverSensorsGetDistance(void);       // mm

unsigned int driverSensorsGetBatteryMv(void);       // Batteriespannung in Millivolt
unsigned char driverSensorsBatteryLow(void);        // 1 = unter VBAT_WARN_MV

unsigned int  driverSensorsIrToMm(unsigned char channel);   // Rohwert -> Lookup-Table -> mm
unsigned int  driverSensorsGetRaw(unsigned char channel);   // Rohwert 0..4095, zum Kalibrieren
SensorData    driverSensorsFetch(void);                     // holt alle Messwerte

#endif /* DRIVERSENSORS_H_ */
