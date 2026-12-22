#include "DisplayManager.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "PulseSensor.h"
#include "FlowSensor.h"
#include "BatteryMonitor.h"
#include "AlarmSystem.h"
#include "OperationTimer.h"

static const int SCREEN_WIDTH = 128;
static const int SCREEN_HEIGHT = 64;
static const uint8_t OLED_ADDR = 0x3C;  // change to 0x3D if needed
static const unsigned long refreshMs = 200;
static const unsigned long flowDisplayIntervalMs = 3000;

static Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
static unsigned long lastRefresh = 0;
static unsigned long lastFlowSelection = 0;
static int selectedFlow = -1;

static float flowValue(const FlowReadings& readings, int index) {
  switch (index) {
    case 0: return readings.blood;
    case 1: return readings.dialysateIn;
    case 2: return readings.dialysateOut;
    default: return 0.0f;
  }
}

static int nextActiveFlow(const FlowReadings& readings, int current) {
  for (int offset = 1; offset <= 3; ++offset) {
    const int candidate = (current + offset + 3) % 3;
    if (flowValue(readings, candidate) > 0.0f) return candidate;
  }
  return -1;
}

static void updateSelectedFlow(const FlowReadings& readings, unsigned long now) {
  if (selectedFlow < 0 || flowValue(readings, selectedFlow) <= 0.0f) {
    selectedFlow = nextActiveFlow(readings, selectedFlow);
    lastFlowSelection = now;
  } else if (now - lastFlowSelection >= flowDisplayIntervalMs) {
    selectedFlow = nextActiveFlow(readings, selectedFlow);
    lastFlowSelection = now;
  }
}

bool displayBegin() {
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) return false;
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setTextWrap(false);
  return true;
}

void displaySplash() {
  display.setCursor(0, 8);
  display.println("Portable Dialysis");
  display.println("Support Device");
  display.setCursor(0, 32);
  display.println("Starting Timer...");
  display.display();
}

void displayUpdate(unsigned long now) {
  if (now - lastRefresh < refreshMs) return;
  lastRefresh = now;

  char timerBuf[12];
  timerFormat(timerBuf, sizeof(timerBuf));
  const FlowReadings& readings = flowReadings();
  updateSelectedFlow(readings, now);
  display.clearDisplay();

  display.setCursor(0, 0);
  display.print("WATER DEMO");
  display.setCursor(78, 0);
  display.print(timerBuf);
  display.drawLine(0, 9, 127, 9, SSD1306_WHITE);

  display.setCursor(0, 12);
  display.print("Battery sample: ");
  display.print(batteryPercentSample());
  display.print("%");

  display.setCursor(0, 22);
  display.print("Pulse: ");
  if (pulseFingerDetected() && pulseBpm() > 0.0f) {
    display.print(pulseBpm(), 0);
    display.print(" BPM");
  } else {
    display.print("-- BPM");
  }

  display.setCursor(0, 32);
  display.print("Air:");
  display.print(airBubbleStatus());
  display.print(" Clot:");
  display.print(clotStatus());

  display.setCursor(0, 44);
  if (selectedFlow < 0) {
    display.print("Flow: No flow detected");
  } else {
    switch (selectedFlow) {
      case 0: display.print("Blood (nominal)"); break;
      case 1: display.print("Dia IN (nominal)"); break;
      case 2: display.print("Dia OUT (nominal)"); break;
    }
    display.setCursor(0, 54);
    display.print(flowValue(readings, selectedFlow), 0);
    display.print(" mL/min");
  }

  display.display();
}
