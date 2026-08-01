#include "Config.h"
#include "Logger.h"
#include <Preferences.h>

AppConfig config;
static Preferences prefs;

void configBegin() { prefs.begin("camper", false); }

void loadConfig() {
  config.network.ssid = prefs.getString("ssid", config.network.ssid);
  config.network.password = prefs.getString("pass", config.network.password);
  config.network.mqttHost = prefs.getString("mqtt", config.network.mqttHost);
  config.network.mqttPort = prefs.getUShort("mqtt_port", config.network.mqttPort);
  config.network.hostname = prefs.getString("host", config.network.hostname);
  config.network.otaPassword = prefs.getString("ota", config.network.otaPassword);
  config.testMode = prefs.getBool("test", config.testMode);
  config.batteryCapacityAh = prefs.getFloat("bat_ah", config.batteryCapacityAh);

  String pins = prefs.getString("pins", "");
  if (pins.length()) {
    JsonDocument doc;
    if (!deserializeJson(doc, pins)) updateConfigFromJson(doc.as<JsonVariantConst>());
  }
  logMessage(LOG_INFO, "config", "configuration loaded from NVS");
}

void saveConfig() {
  prefs.putString("ssid", config.network.ssid);
  prefs.putString("pass", config.network.password);
  prefs.putString("mqtt", config.network.mqttHost);
  prefs.putUShort("mqtt_port", config.network.mqttPort);
  prefs.putString("host", config.network.hostname);
  prefs.putString("ota", config.network.otaPassword);
  prefs.putBool("test", config.testMode);
  prefs.putFloat("bat_ah", config.batteryCapacityAh);
  JsonDocument pinsDoc;
  writePinMapJson(pinsDoc["pins"].to<JsonArray>());
  String pins; serializeJson(pinsDoc, pins);
  prefs.putString("pins", pins);
  logMessage(LOG_INFO, "config", "configuration saved to NVS");
}

static uint8_t pin(JsonVariantConst v, uint8_t fallback) { return v.is<uint8_t>() ? v.as<uint8_t>() : fallback; }

void updateConfigFromJson(JsonVariantConst json) {
  if (json["network"].is<JsonObjectConst>()) {
    JsonObjectConst n = json["network"];
    if (n["ssid"].is<const char*>()) config.network.ssid = n["ssid"].as<const char*>();
    if (n["password"].is<const char*>()) config.network.password = n["password"].as<const char*>();
    if (n["mqttHost"].is<const char*>()) config.network.mqttHost = n["mqttHost"].as<const char*>();
    if (n["mqttPort"].is<uint16_t>()) config.network.mqttPort = n["mqttPort"];
    if (n["hostname"].is<const char*>()) config.network.hostname = n["hostname"].as<const char*>();
    if (n["otaPassword"].is<const char*>()) config.network.otaPassword = n["otaPassword"].as<const char*>();
  }
  if (json["pins"].is<JsonObjectConst>()) {
    JsonObjectConst p = json["pins"];
    config.pins.lightMain = pin(p["lightMain"], config.pins.lightMain);
    config.pins.lightKitchen = pin(p["lightKitchen"], config.pins.lightKitchen);
    config.pins.lightBed = pin(p["lightBed"], config.pins.lightBed);
    config.pins.lightOutside = pin(p["lightOutside"], config.pins.lightOutside);
    config.pins.relayBoiler = pin(p["relayBoiler"], config.pins.relayBoiler);
    config.pins.relayWasteHeat = pin(p["relayWasteHeat"], config.pins.relayWasteHeat);
    config.pins.relayPump = pin(p["relayPump"], config.pins.relayPump);
    config.pins.fanDir1 = pin(p["fanDir1"], config.pins.fanDir1);
    config.pins.fanDir2 = pin(p["fanDir2"], config.pins.fanDir2);
    config.pins.fanPwm = pin(p["fanPwm"], config.pins.fanPwm);
    config.pins.ds18b20 = pin(p["ds18b20"], config.pins.ds18b20);
    config.pins.tankTrig = pin(p["tankTrig"], config.pins.tankTrig);
    config.pins.tankEcho = pin(p["tankEcho"], config.pins.tankEcho);
    config.pins.door = pin(p["door"], config.pins.door);
    config.pins.smokeAdc = pin(p["smokeAdc"], config.pins.smokeAdc);
    config.pins.i2cSda = pin(p["i2cSda"], config.pins.i2cSda);
    config.pins.i2cScl = pin(p["i2cScl"], config.pins.i2cScl);
    config.pins.rgbwStrip = pin(p["rgbwStrip"], config.pins.rgbwStrip);
  }
  if (json["automation"].is<JsonObjectConst>()) {
    JsonObjectConst a = json["automation"];
    config.automation.doorLightEnabled = a["doorLightEnabled"] | config.automation.doorLightEnabled;
    config.automation.doorBrightness = a["doorBrightness"] | config.automation.doorBrightness;
    config.automation.doorSeconds = a["doorSeconds"] | config.automation.doorSeconds;
    config.automation.darkLux = a["darkLux"] | config.automation.darkLux;
    config.automation.fanTemperature = a["fanTemperature"] | config.automation.fanTemperature;
  }
}

void writeConfigJson(JsonDocument& doc) {
  doc["network"]["ssid"] = config.network.ssid;
  doc["network"]["mqttHost"] = config.network.mqttHost;
  doc["network"]["mqttPort"] = config.network.mqttPort;
  doc["network"]["hostname"] = config.network.hostname;
  doc["network"]["otaEnabled"] = true;
  doc["testMode"] = config.testMode;
  doc["batteryCapacityAh"] = config.batteryCapacityAh;
  writePinMapJson(doc["pinMap"].to<JsonArray>());
}

void writePinMapJson(JsonArray pins) {
  auto add = [&](const char* key, const char* name, const char* module, uint8_t gpio, const char* power, const char* signal) {
    JsonObject o = pins.add<JsonObject>(); o["key"] = key; o["device"] = name; o["module"] = module; o["gpio"] = gpio; o["power"] = power; o["signal"] = signal;
  };
  add("lightMain", "Hlavní LED světlo", "MOSFET PWM IN1", config.pins.lightMain, "12V LED", "PWM");
  add("lightKitchen", "Kuchyňské světlo", "MOSFET PWM IN2", config.pins.lightKitchen, "12V LED", "PWM");
  add("lightBed", "Světlo postel", "MOSFET PWM IN3", config.pins.lightBed, "12V LED", "PWM");
  add("lightOutside", "Venkovní světlo", "MOSFET PWM IN4", config.pins.lightOutside, "12V LED", "PWM");
  add("relayBoiler", "Boiler", "Relé", config.pins.relayBoiler, "12V", "DIGITAL");
  add("relayWasteHeat", "Vyhřívání odpadu", "Relé", config.pins.relayWasteHeat, "12V", "DIGITAL");
  add("relayPump", "Vodní čerpadlo", "Relé", config.pins.relayPump, "12V", "DIGITAL");
  add("fanDir1", "Ventilátor směr 1", "H-bridge", config.pins.fanDir1, "12V", "DIGITAL");
  add("fanDir2", "Ventilátor směr 2", "H-bridge", config.pins.fanDir2, "12V", "DIGITAL");
  add("fanPwm", "Ventilátor PWM", "MOSFET", config.pins.fanPwm, "12V", "PWM");
  add("ds18b20", "DS18B20 DATA", "OneWire", config.pins.ds18b20, "3.3V/5V", "DATA");
  add("tankTrig", "Nádrž TRIG", "Ultrazvuk", config.pins.tankTrig, "5V", "TRIG");
  add("tankEcho", "Nádrž ECHO", "Dělič napětí", config.pins.tankEcho, "3.3V", "ECHO");
  add("door", "Dveřní kontakt", "INPUT_PULLUP", config.pins.door, "GND", "LOW=open");
  add("smokeAdc", "Kouřový senzor", "ADC", config.pins.smokeAdc, "5V sensor", "ADC");
  add("i2cSda", "I2C SDA", "INA228 + MPU6050", config.pins.i2cSda, "3.3V", "I2C");
  add("i2cScl", "I2C SCL", "INA228 + MPU6050", config.pins.i2cScl, "3.3V", "I2C");
  add("rgbwStrip", "RGBW pásek", "SK6812/WS2812", config.pins.rgbwStrip, "5V data", "DATA");
}
