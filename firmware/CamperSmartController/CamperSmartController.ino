#include <Arduino.h>
#include <esp_task_wdt.h>
#include "Logger.h"
#include "Config.h"
#include "Lights.h"
#include "Sensors.h"
#include "Battery.h"
#include "Automation.h"
#include "Communication.h"

void setup() {
  logBegin();
  configBegin();
  loadConfig();
  esp_task_wdt_init(8, true);
  esp_task_wdt_add(NULL);
  lightsBegin();
  sensorsBegin();
  batteryBegin();
  automationBegin();
  communicationBegin();
  logMessage(LOG_INFO, "boot", "Camper Smart Controller ready for Arduino IDE");
}

void loop() {
  esp_task_wdt_reset();
  sensorsLoop();
  batteryLoop();
  automationLoop();
  lightsLoop();
  communicationLoop();
  delay(10);
}
