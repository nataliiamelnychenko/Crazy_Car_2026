#ifndef DRIVERSENSORS_H_
#define DRIVERSENSORS_H_

#define DISTANCE_PER_EDGE_MM 1UL  // VORLAEUFIGER WERT!

void driverSensorsInit(void);

unsigned long driverSensorsGetSpeed(void);
unsigned long driverSensorsGetDistance(void);

#endif /* DRIVERSENSORS_H_ */
