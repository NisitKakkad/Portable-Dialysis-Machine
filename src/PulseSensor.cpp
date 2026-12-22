#include "PulseSensor.h"

static const int PULSE_PIN = 34;
static const unsigned long sampleIntervalMs = 20;
static const int pulseThreshold = 2000;
static const unsigned long minBeatGapMs = 300;
static const unsigned long maxBeatGapMs = 2000;
static const int FINGER_MIN = 300;
static const int FINGER_MAX = 3800;
static const unsigned long fingerTimeoutMs = 400;

static unsigned long lastSampleTime = 0;
static unsigned long lastBeatTime = 0;
static unsigned long lastFingerSignalTime = 0;
static bool aboveThreshold = false;
static bool fingerDetected = false;
static float bpm = 0.0f;

void pulseBegin() {
  analogReadResolution(12);
}

void pulseUpdate(unsigned long now) {
  if (now - lastSampleTime < sampleIntervalMs) return;
  lastSampleTime = now;

  int signalVal = analogRead(PULSE_PIN);
  if (signalVal > FINGER_MIN && signalVal < FINGER_MAX) lastFingerSignalTime = now;
  fingerDetected = (now - lastFingerSignalTime) <= fingerTimeoutMs;

  if (!fingerDetected) {
    bpm = 0.0f;
    aboveThreshold = false;
    lastBeatTime = 0;
  } else if (signalVal > pulseThreshold && !aboveThreshold) {
    aboveThreshold = true;
    unsigned long gap = now - lastBeatTime;
    if (lastBeatTime > 0 && gap >= minBeatGapMs && gap <= maxBeatGapMs) {
      float instantBpm = 60000.0f / gap;
      bpm = (bpm == 0.0f) ? instantBpm : (bpm * 0.7f + instantBpm * 0.3f);
    }
    lastBeatTime = now;
  } else if (signalVal < pulseThreshold - 150) {
    aboveThreshold = false;
  }
}

bool pulseFingerDetected() { return fingerDetected; }
float pulseBpm() { return bpm; }
