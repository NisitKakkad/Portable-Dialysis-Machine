#include "AlarmSystem.h"

static const int BUZZER_PIN = 25;

void alarmBegin() {
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
}

const char* clotStatus() { return "N/A"; }
const char* airBubbleStatus() { return "N/A"; }
