#ifndef DRIVERSENSORS_H_
#define DRIVERSENSORS_H_

// Gemessen (Meilstein2/Drehzahmessung.pdf): 10 Radumdrehungen = 214 Flanken,
// Radumfang 2 * pi * 35 mm = 219,8 mm  ->  219,8 / 21,4 = 10,27 mm je Flanke.
// In Mikrometern, damit die Nachkommastellen nicht verloren gehen.
#define DISTANCE_PER_EDGE_UM 10270UL

void driverSensorsInit(void);

unsigned long driverSensorsGetSpeed(void);
unsigned long driverSensorsGetDistance(void);

#endif /* DRIVERSENSORS_H_ */
