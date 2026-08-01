#include "Automation.h"
#include "Config.h"
#include "State.h"
#include "Lights.h"
#include "Logger.h"

static uint32_t doorLightUntil = 0;

void automationBegin() { logMessage(LOG_INFO, "automation", "rule engine started"); }

void automationLoop() {
  if (config.automation.doorLightEnabled && state.sensors.doorOpen && state.sensors.lux < config.automation.darkLux) {
    setLight("main", true, config.automation.doorBrightness);
    doorLightUntil = millis() + config.automation.doorSeconds * 1000UL;
  }
  if (doorLightUntil && millis() > doorLightUntil) { setLight("main", false); doorLightUntil = 0; }
  if (state.sensors.interior > config.automation.fanTemperature) { state.fan.on = true; state.fan.speed = 65; state.fan.direction = "outside"; }
  if (state.water.freshPercent < 10) logMessage(LOG_WARN, "automation", "fresh water below 10 percent");
}
