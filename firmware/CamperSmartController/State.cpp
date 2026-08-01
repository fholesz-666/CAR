#include "State.h"
#include "Config.h"
#include "Logger.h"
#include <WiFi.h>

CamperState state;

static void writeLight(JsonObject o, const LightState& l) { o["on"] = l.on; o["brightness"] = l.brightness; o["minBrightness"] = l.minBrightness; o["color"] = l.color; o["whiteTemp"] = l.whiteTemp; }

void writeUnifiedStateJson(JsonDocument& doc) {
  doc["schema"] = "camper.state.v1";
  doc["device"]["hostname"] = config.network.hostname;
  doc["device"]["ip"] = WiFi.localIP().toString();
  doc["device"]["wifi"] = WiFi.isConnected();
  doc["device"]["rssi"] = WiFi.isConnected() ? WiFi.RSSI() : 0;
  doc["mode"] = state.mode;
  doc["updatedAtMs"] = millis();

  doc["battery"]["voltage"] = state.battery.voltage;
  doc["battery"]["current"] = state.battery.current;
  doc["battery"]["power"] = state.battery.power;
  doc["battery"]["soc"] = state.battery.soc;
  doc["battery"]["consumedAh"] = state.battery.consumedAh;
  doc["battery"]["chargedAh"] = state.battery.chargedAh;
  doc["solar"]["voltage"] = state.solar.voltage;
  doc["solar"]["current"] = state.solar.current;
  doc["solar"]["power"] = state.solar.power;
  doc["solar"]["irradiance"] = state.solar.irradiance;

  writeLight(doc["lights"]["main"].to<JsonObject>(), state.mainLight);
  writeLight(doc["lights"]["kitchen"].to<JsonObject>(), state.kitchenLight);
  writeLight(doc["lights"]["bed"].to<JsonObject>(), state.bedLight);
  writeLight(doc["lights"]["outside"].to<JsonObject>(), state.outsideLight);

  doc["water"]["fresh"]["percent"] = state.water.freshPercent;
  doc["water"]["fresh"]["liters"] = state.water.freshLiters;
  doc["water"]["waste"]["percent"] = state.water.wastePercent;
  doc["water"]["waste"]["liters"] = state.water.wasteLiters;
  doc["fan"]["on"] = state.fan.on;
  doc["fan"]["speed"] = state.fan.speed;
  doc["fan"]["direction"] = state.fan.direction;
  doc["devices"]["pump"] = state.devices.pump;
  doc["devices"]["boiler"] = state.devices.boiler;
  doc["devices"]["wasteHeat"] = state.devices.wasteHeat;
  doc["devices"]["inverter230"] = state.devices.inverter230;
  doc["sensors"]["temperatures"]["interior"] = state.sensors.interior;
  doc["sensors"]["temperatures"]["outside"] = state.sensors.outside;
  doc["sensors"]["temperatures"]["fridge"] = state.sensors.fridge;
  doc["sensors"]["temperatures"]["technical"] = state.sensors.technical;
  doc["sensors"]["doorOpen"] = state.sensors.doorOpen;
  doc["sensors"]["smokeAlarm"] = state.sensors.smokeAlarm;
  doc["sensors"]["lux"] = state.sensors.lux;
  doc["sensors"]["pitch"] = state.sensors.pitch;
  doc["sensors"]["roll"] = state.sensors.roll;
  writeLogsJson(doc["logs"].to<JsonArray>());
}

String unifiedStateJson() { JsonDocument doc; writeUnifiedStateJson(doc); String out; serializeJson(doc, out); return out; }
