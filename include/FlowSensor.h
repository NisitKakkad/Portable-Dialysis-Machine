#pragma once
#include <Arduino.h>

struct FlowReadings {
  float blood;        // mL/min
  float dialysateIn;  // mL/min
  float dialysateOut; // mL/min
};

void flowBegin();
bool flowUpdate(unsigned long now);  // true when new values are ready
const FlowReadings& flowReadings();
