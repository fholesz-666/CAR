#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>

struct LightState { bool on = false; uint8_t brightness = 0; uint8_t minBrightness = 3; String color = "#ffffff"; uint16_t whiteTemp = 3200; };
struct FanState { bool on = false; uint8_t speed = 0; String direction = "off"; };
struct BatteryState { float voltage = 13.2; float current = -5.4; float power = 71; float soc = 82; float consumedAh = 0; float chargedAh = 0; };
struct SolarState { float voltage = 38.4; float current = 7.2; float power = 276; uint8_t irradiance = 64; };
struct WaterState { uint8_t freshPercent = 68; uint8_t wastePercent = 24; uint16_t freshLiters = 82; uint16_t wasteLiters = 19; };
struct SensorState { float interior = 22.6; float outside = 18.1; float fridge = 4.2; float technical = 28.8; bool doorOpen = false; bool smokeAlarm = false; float lux = 18; float pitch = 2; float roll = 1; };
struct DeviceState { bool pump = false; bool boiler = false; bool wasteHeat = false; bool inverter230 = true; };
struct CamperState { LightState mainLight, kitchenLight, bedLight, outsideLight; FanState fan; BatteryState battery; SolarState solar; WaterState water; SensorState sensors; DeviceState devices; String mode = "Eco"; };

extern CamperState state;
void writeUnifiedStateJson(JsonDocument& doc);
String unifiedStateJson();
