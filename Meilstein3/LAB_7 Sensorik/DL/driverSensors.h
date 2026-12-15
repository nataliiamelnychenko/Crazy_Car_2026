#ifndef DRIVERSENSORS_H_
#define DRIVERSENSORS_H_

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
 * Spannungsteiler der Batteriemessung.
 * TODO: Die beiden Widerstaende im Schaltplan ablesen und eintragen:
 *       VBAT = U_ADC * (R1 + R2) / R2
 * Solange hier 1/1 steht, zeigt driverSensorsGetBatteryMv() nur die
 * Spannung am Pin (max. 2500 mV), nicht die Akkuspannung.
 */
#define VBAT_DIVIDER_NUM    153     // R1 + R2 = 120k + 33k (Schaltplan Blatt 2)
#define VBAT_DIVIDER_DEN    33      // R2 = 33k  -> Vollausschlag 2,5 V * 153/33 = 11,59 V
// Grenze: 4095 * 2500 * VBAT_DIVIDER_NUM muss in 32 Bit passen -> NUM hoechstens ca. 400

#define VBAT_WARN_MV        6600    // darunter: Akku leer, Fahrbetrieb einstellen

// ##### Funktionen #####
void driverSensorsInit(void);

unsigned long driverSensorsGetSpeed(void);          // mm/s
unsigned long driverSensorsGetDistance(void);       // mm

unsigned int driverSensorsGetBatteryMv(void);       // Batteriespannung in Millivolt
unsigned char driverSensorsBatteryLow(void);        // 1 = unter VBAT_WARN_MV

#endif /* DRIVERSENSORS_H_ */
