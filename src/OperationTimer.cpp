#include "OperationTimer.h"
#include <stdio.h>

static const int TIMER_BTN_PIN = 33;  // active LOW
static const unsigned long debounceMs = 250;

static bool running = false;
static unsigned long startMs = 0;
static unsigned long lastDebounceMs = 0;

void timerBegin() {
  pinMode(TIMER_BTN_PIN, INPUT_PULLUP);
}

void timerStart() {
  startMs = millis();
  running = true;
}

void timerHandleButton(unsigned long now) {
  if (digitalRead(TIMER_BTN_PIN) == LOW && (now - lastDebounceMs >= debounceMs)) {
    lastDebounceMs = now;
    timerStart();
  }
}

void timerFormat(char* outBuf, size_t bufLen) {
  unsigned long total = running ? (millis() - startMs) / 1000UL : 0;
  unsigned int hours = total / 3600UL;
  unsigned int minutes = (total % 3600UL) / 60UL;
  unsigned int seconds = total % 60UL;
  if (hours > 0) {
    snprintf(outBuf, bufLen, "%u:%02u:%02u", hours, minutes, seconds);
  } else {
    snprintf(outBuf, bufLen, "%02u:%02u", minutes, seconds);
  }
}
