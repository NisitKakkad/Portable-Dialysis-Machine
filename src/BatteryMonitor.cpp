#include "BatteryMonitor.h"

// PLACEHOLDER: not a real measurement. Read the ADC (GPIO35) here once
// a voltage divider is wired.
static const int sampleBatteryPct = 85;

void batteryBegin() {}
int batteryPercentSample() { return sampleBatteryPct; }
