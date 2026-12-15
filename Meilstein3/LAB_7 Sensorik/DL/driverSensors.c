#include "driverSensors.h"
#include "halTimerA0.h"
#include "halADC12.h"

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
    return ((unsigned long)edges * DISTANCE_PER_EDGE_UM * 10UL) / 1000UL;   // mm/s
}


unsigned long driverSensorsGetDistance(void)
{
    unsigned long totalEdges;

    totalEdges = halTimerA0GetTotalEdgeCount();

    return (totalEdges * DISTANCE_PER_EDGE_UM) / 1000UL;                    // mm
}


// ##### Einheit 7: Batteriespannung #####

/*
 * Rohwert -> Millivolt, in zwei Schritten:
 *   1. U_ADC = roh * ADC_VREF_MV / ADC_MAX_VALUE        (Spannung am Pin)
 *   2. VBAT  = U_ADC * VBAT_DIVIDER_NUM / VBAT_DIVIDER_DEN
 *
 * Gewaehlter Weg: alles in unsigned long (32 Bit) rechnen und ERST AM ENDE
 * teilen. 4095 * 2500 = 10 237 500 passt nicht in 16 Bit (max. 65535), wohl
 * aber in 32 Bit. Weil nur einmal geteilt wird, entsteht nur ein einziger
 * Rundungsfehler (Abschneiden) von hoechstens 1 mV. Wuerde man zuerst teilen
 * (2500 / 4095 = 0 in Ganzzahlen!), waere das Ergebnis immer 0.
 */
unsigned int driverSensorsGetBatteryMv(void)
{
    unsigned long raw = halADC12GetValue(ADC_CH_VBAT);

    return (unsigned int)((raw * ADC_VREF_MV * VBAT_DIVIDER_NUM) /
                          ((unsigned long)ADC_MAX_VALUE * VBAT_DIVIDER_DEN));
}

unsigned char driverSensorsBatteryLow(void)
{
    return (driverSensorsGetBatteryMv() < VBAT_WARN_MV) ? 1 : 0;
}
