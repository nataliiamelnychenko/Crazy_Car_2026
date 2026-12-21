#include "driverSensors.h"
#include "halTimerA0.h"
#include "halADC12.h"
#include "driverTof.h"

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


// ##### Einheit 7: IR-Abstand (vorgegeben) #####

unsigned int driverSensorsGetRaw(unsigned char channel)
{
    return halADC12GetValue(channel);
}

unsigned int driverSensorsIrToMm(unsigned char channel)
{
    if (channel > ADC_CH_IR3) return 0;     // nur IR1 .. IR3
    return irLut[channel][halADC12GetValue(channel) >> LUT_SHIFT];
}


// ##### Einheit 7: alle Messwerte (vorgegeben) #####

static SensorData sensData;     // bleibt zwischen den Aufrufen erhalten

SensorData driverSensorsFetch(void)
{
    sensData.ir1    = driverSensorsIrToMm(ADC_CH_IR1);
    sensData.ir2    = driverSensorsIrToMm(ADC_CH_IR2);
    sensData.ir3    = driverSensorsIrToMm(ADC_CH_IR3);
    sensData.uBatMv = driverSensorsGetBatteryMv();
    sensData.speed  = (unsigned int)driverSensorsGetSpeed();   // unser Name aus Einheit 4

    // ToF: schreibt nur bei gueltigem Wert (Rueckgabe 0),
    // sonst bleibt der letzte gueltige Wert in sensData stehen.
    // Ergaenzung: ein Sensor, der bei der Adressvergabe ausgefallen ist
    // (driverTofGetStatus() = 1), wird nicht gefragt - spart Buszeit.
    if (!driverTofGetStatus(TOF_LEFT))  driverTofGetDistance(TOF_ADDR_LEFT,  &sensData.tofLeft);
    if (!driverTofGetStatus(TOF_MID))   driverTofGetDistance(TOF_ADDR_MID,   &sensData.tofMid);
    if (!driverTofGetStatus(TOF_RIGHT)) driverTofGetDistance(TOF_ADDR_RIGHT, &sensData.tofRight);

    return sensData;            // Kopie fuer den Aufrufer
}
