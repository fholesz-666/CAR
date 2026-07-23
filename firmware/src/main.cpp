#include <Arduino.h>
#include <WiFi.h>
#include <esp_task_wdt.h>
#include "config.h"
#include "lights.h"
#include "sensors.h"
#include "battery.h"
#include "mqtt.h"
#include "api.h"
#include "automation.h"
#include "pins.h"
bool fanOn=false;int fanSpeed=0;String fanDirection="off";
void connectWiFi(){WiFi.mode(WIFI_STA);WiFi.begin(config.net.ssid.c_str(),config.net.password.c_str());uint32_t start=millis();while(WiFi.status()!=WL_CONNECTED&&millis()-start<12000){delay(300);Serial.print('.');}if(WiFi.status()!=WL_CONNECTED){Serial.println("AP fallback");WiFi.softAP("CamperController","camper1234");}else Serial.println(WiFi.localIP());}
void setup(){Serial.begin(115200);loadConfig();connectWiFi();esp_task_wdt_init(8,true);esp_task_wdt_add(NULL);lightsSetup();sensorsSetup();batterySetup();automationSetup();mqttSetup();apiSetup();Serial.println("Camper smart controller ready");}
void loop(){esp_task_wdt_reset();if(WiFi.status()!=WL_CONNECTED&&WiFi.getMode()==WIFI_STA)connectWiFi();sensorsLoop();batteryLoop();automationLoop();lightsLoop();mqttLoop();apiLoop();delay(10);}
