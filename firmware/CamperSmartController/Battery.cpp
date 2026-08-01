#include "Battery.h"
#include "Config.h"
#include "State.h"
#include "Logger.h"
#include <Arduino.h>

void batteryBegin() { logMessage(LOG_INFO, "battery", "INA228 interface ready; using simulator values when testMode=true"); }

void batteryLoop() {
  static uint32_t last = millis(); uint32_t now = millis(); float hours = (now - last) / 3600000.0; if (hours <= 0) return; last = now;
  if (config.testMode) { state.solar.power = 240 + 90 * sin(now / 60000.0); state.solar.current = state.solar.power / max(state.solar.voltage, 1.0f); state.battery.current = (state.solar.power - 95) / state.battery.voltage; }
  float ah = state.battery.current * hours; if (ah >= 0) state.battery.chargedAh += ah; else state.battery.consumedAh += -ah;
  state.battery.soc = constrain(state.battery.soc + (ah / config.batteryCapacityAh * 100.0), 0.0f, 100.0f);
  state.battery.voltage = 12.0 + 1.4 * state.battery.soc / 100.0;
  state.battery.power = abs(state.battery.voltage * state.battery.current);
}
