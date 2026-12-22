#include "FlowSensor.h"

static const int FLOW1_BLOOD_PIN = 27;
static const int FLOW2_DIA_IN_PIN = 26;
static const int FLOW3_DIA_OUT_PIN = 14;
// Nominal YF-S401 factors; replace each with its experimentally measured value.
static const float BLOOD_PULSES_PER_LITER = 5880.0f;
static const float DIA_IN_PULSES_PER_LITER = 5880.0f;
static const float DIA_OUT_PULSES_PER_LITER = 5880.0f;
static const unsigned long calcIntervalMs = 1000;

static volatile unsigned long count1 = 0;
static volatile unsigned long count2 = 0;
static volatile unsigned long count3 = 0;
static unsigned long lastCalcTime = 0;
static FlowReadings readings = {0.0f, 0.0f, 0.0f};

static void IRAM_ATTR onFlow1Pulse() { count1++; }
static void IRAM_ATTR onFlow2Pulse() { count2++; }
static void IRAM_ATTR onFlow3Pulse() { count3++; }

static float toMlPerMin(unsigned long pulses, unsigned long elapsedMs, float pulsesPerLiter) {
  return (((pulses / pulsesPerLiter) * 60000.0f) / elapsedMs) * 1000.0f;
}

void flowBegin() {
  pinMode(FLOW1_BLOOD_PIN, INPUT_PULLUP);
  pinMode(FLOW2_DIA_IN_PIN, INPUT_PULLUP);
  pinMode(FLOW3_DIA_OUT_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(FLOW1_BLOOD_PIN), onFlow1Pulse, FALLING);
  attachInterrupt(digitalPinToInterrupt(FLOW2_DIA_IN_PIN), onFlow2Pulse, FALLING);
  attachInterrupt(digitalPinToInterrupt(FLOW3_DIA_OUT_PIN), onFlow3Pulse, FALLING);
  lastCalcTime = millis();
}

bool flowUpdate(unsigned long now) {
  if (now - lastCalcTime < calcIntervalMs) return false;
  unsigned long elapsedMs = now - lastCalcTime;
  lastCalcTime = now;

  noInterrupts();
  unsigned long p1 = count1, p2 = count2, p3 = count3;
  count1 = 0;
  count2 = 0;
  count3 = 0;
  interrupts();

  readings.blood = toMlPerMin(p1, elapsedMs, BLOOD_PULSES_PER_LITER);
  readings.dialysateIn = toMlPerMin(p2, elapsedMs, DIA_IN_PULSES_PER_LITER);
  readings.dialysateOut = toMlPerMin(p3, elapsedMs, DIA_OUT_PULSES_PER_LITER);
  return true;
}

const FlowReadings& flowReadings() { return readings; }
