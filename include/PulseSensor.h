#pragma once
#include <Arduino.h>

void pulseBegin();
void pulseUpdate(unsigned long now);
bool pulseFingerDetected();
float pulseBpm();
