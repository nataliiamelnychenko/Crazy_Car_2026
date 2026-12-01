#include "driverSensors.h"
#include "halTimerA0.h"

void driverSensorsInit(void)
{
    // Aktuell keine zusaetzliche Initialisierung notwendig
}


unsigned long driverSensorsGetSpeed(void)
{
    unsigned int edges;

    // Anzahl der Flanken im letzten Messfenster
    edges = halTimerA0GetEdgeCount();

    // Messfenster = ca. 100 ms
    // Geschwindigkeit = Strecke / Zeit
    return (unsigned long)edges * DISTANCE_PER_EDGE_MM * 10UL;
}


unsigned long driverSensorsGetDistance(void)
{
    unsigned long totalEdges;

    totalEdges = halTimerA0GetTotalEdgeCount();

    return totalEdges * DISTANCE_PER_EDGE_MM;
}
