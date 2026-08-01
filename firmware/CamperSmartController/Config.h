#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>

struct PinConfig {
  uint8_t lightMain = 25;
  uint8_t lightKitchen = 26;
  uint8_t lightBed = 27;
  uint8_t lightOutside = 14;
  uint8_t relayBoiler = 13;
  uint8_t relayWasteHeat = 12;
  uint8_t relayPump = 33;
  uint8_t fanDir1 = 32;
  uint8_t fanDir2 = 15;
  uint8_t fanPwm = 4;
  uint8_t ds18b20 = 18;
  uint8_t tankTrig = 5;
  uint8_t tankEcho = 19;
  uint8_t door = 23;
  uint8_t smokeAdc = 34;
  uint8_t i2cSda = 21;
  uint8_t i2cScl = 22;
  uint8_t rgbwStrip = 2;
};

struct NetworkConfig {
  String ssid = "";
  String password = "";
  String mqttHost = "192.168.4.2";
  uint16_t mqttPort = 1883;
  String hostname = "camper-controller";
  String otaPassword = "camper-ota";
};

struct AutomationConfig {
  bool doorLightEnabled = true;
  uint8_t doorBrightness = 30;
  uint16_t doorSeconds = 60;
  uint16_t darkLux = 30;
  float fanTemperature = 30.0;
};

struct AppConfig {
  NetworkConfig network;
  PinConfig pins;
  AutomationConfig automation;
  float batteryCapacityAh = 314.0;
  bool testMode = true;
};

extern AppConfig config;

void configBegin();
void loadConfig();
void saveConfig();
void updateConfigFromJson(JsonVariantConst json);
void writeConfigJson(JsonDocument& doc);
void writePinMapJson(JsonArray pins);
