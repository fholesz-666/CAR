#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "config.h"
#include "mqtt.h"
WiFiClient wifi;PubSubClient mqtt(wifi);void setLight(const String&,bool,int);String lightsJson();String batteryJson();String sensorsJson();extern int freshPct,wastePct;extern bool fanOn;extern int fanSpeed;extern String fanDirection;
static void cb(char*topic,byte*payload,unsigned int len){JsonDocument d;deserializeJson(d,payload,len);String t(topic);if(t.startsWith("camper/light/")&&t.endsWith("/set")){String id=t.substring(13,t.length()-4);setLight(id,d["on"]|true,d["brightness"]|-1);}if(t=="camper/climate/fan/set"){fanOn=d["on"]|true;fanSpeed=d["speed"]|fanSpeed;fanDirection=(const char*)(d["direction"]|fanDirection.c_str());}}
static void ensure(){if(mqtt.connected())return;mqtt.setServer(config.net.mqttHost.c_str(),config.net.mqttPort);while(!mqtt.connected()){Serial.println("MQTT reconnect");mqtt.connect("camper-esp32");delay(500);}mqtt.subscribe("camper/light/+/set");mqtt.subscribe("camper/climate/fan/set");}
void publishAll(){mqtt.publish("camper/status",sensorsJson().c_str(),true);mqtt.publish("camper/lights/state",lightsJson().c_str(),true);mqtt.publish("camper/battery/state",batteryJson().c_str(),true);char b[96];snprintf(b,sizeof(b),"{\"percent\":%d}",freshPct);mqtt.publish("camper/water/fresh",b,true);snprintf(b,sizeof(b),"{\"percent\":%d}",wastePct);mqtt.publish("camper/water/waste",b,true);snprintf(b,sizeof(b),"{\"on\":%s,\"speed\":%d,\"direction\":\"%s\"}",fanOn?"true":"false",fanSpeed,fanDirection.c_str());mqtt.publish("camper/fan/state",b,true);}
void mqttSetup(){mqtt.setCallback(cb);}void mqttLoop(){ensure();mqtt.loop();static uint32_t last=0;if(millis()-last>2000){last=millis();publishAll();}}
