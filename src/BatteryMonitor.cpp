#include "BatteryMonitor.h"

static const int BATTERY_PIN = 35;
static const int ADC_SAMPLES = 16;
static const float ADC_REFERENCE_MV = 1000.0f;
static const float R1_OHMS = 100000.0f;
static const float R2_OHMS = 100000.0f;
static const float EMPTY_VOLTAGE = 3.0f;
static const float FULL_VOLTAGE = 4.2f;

void batteryBegin() {
  analogReadResolution(12);
#if defined(ESP32)
  analogSetPinAttenuation(BATTERY_PIN, ADC_11db);
#endif
}

int batteryPercentSample() {
  long adcMvTotal = 0;

  for (int i = 0; i < ADC_SAMPLES; ++i) {
#if defined(ESP32)
    adcMvTotal += analogReadMilliVolts(BATTERY_PIN);
#else
    adcMvTotal += analogRead(BATTERY_PIN) * 3300L / 4095L;
#endif
  }

  float dividerMv = adcMvTotal / static_cast<float>(ADC_SAMPLES);
  float batteryVoltage = dividerMv / ADC_REFERENCE_MV *
                         ((R1_OHMS + R2_OHMS) / R2_OHMS);

  if (batteryVoltage <= EMPTY_VOLTAGE) return 0;
  if (batteryVoltage >= FULL_VOLTAGE) return 100;

  float percentage = (batteryVoltage - EMPTY_VOLTAGE) /
                     (FULL_VOLTAGE - EMPTY_VOLTAGE) * 100.0f;
  return static_cast<int>(percentage + 0.5f);
}
