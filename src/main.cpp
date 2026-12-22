#include <Arduino.h>
#include "PulseSensor.h"
#include "FlowSensor.h"
#include "BatteryMonitor.h"
#include "AlarmSystem.h"
#include "OperationTimer.h"
#include "DisplayManager.h"

static void printStatus() {
  char timerBuf[12];
  timerFormat(timerBuf, sizeof(timerBuf));
  const FlowReadings& f = flowReadings();

  Serial.print("OpTime: ");       Serial.print(timerBuf);
  Serial.print(" | Battery sample: "); Serial.print(batteryPercentSample());
  Serial.print("% | BPM: ");      Serial.print(pulseBpm(), 1);
  Serial.print(" | Clot: ");      Serial.print(clotStatus());
  Serial.print(" | Air: ");       Serial.print(airBubbleStatus());
  Serial.print(" | F1 Blood: ");  Serial.print(f.blood, 0);
  Serial.print(" mL/min | F2 DiaIN: ");  Serial.print(f.dialysateIn, 0);
  Serial.print(" mL/min | F3 DiaOUT: "); Serial.print(f.dialysateOut, 0);
  Serial.println(" mL/min");
}

void setup() {
  Serial.begin(115200);
  Serial.println("Flow calibration: nominal 5880 pulses/L per channel; verify experimentally.");
  pulseBegin();
  alarmBegin();
  batteryBegin();
  timerBegin();

  if (!displayBegin()) {
    Serial.println("SSD1306 allocation failed. Check D21/D22 or address.");
    while (true) delay(100);
  }
  displaySplash();
  delay(1200);

  timerStart();
  flowBegin();
}

void loop() {
  unsigned long now = millis();
  timerHandleButton(now);
  pulseUpdate(now);
  if (flowUpdate(now)) printStatus();
  displayUpdate(now);
}
