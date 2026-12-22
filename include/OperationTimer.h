#pragma once
#include <Arduino.h>

void timerBegin();                    // sets up the button pin
void timerStart();                    // start or reset
void timerHandleButton(unsigned long now);
void timerFormat(char* outBuf, size_t bufLen);
