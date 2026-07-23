#include <Arduino.h>
#include <ArduinoJson.h>
#include "config.h"
#include "battery.h"
float battVoltage=13.2,battCurrent=-5.4,battPower=71,battSoc=82,consumedAh=0,chargedAh=0,solarVoltage=38,solarCurrent=7,solarPower=260;
String batteryJson(){JsonDocument d;d["voltage"]=battVoltage;d["current"]=battCurrent;d["power"]=battPower;d["soc"]=battSoc;d["consumedAh"]=consumedAh;d["chargedAh"]=chargedAh;d["solar_voltage"]=solarVoltage;d["solar_current"]=solarCurrent;d["solar_power"]=solarPower;String s;serializeJson(d,s);return s;}
void batterySetup(){}
void batteryLoop(){static uint32_t last=millis();uint32_t now=millis();float hours=(now-last)/3600000.0;if(hours<=0)return;last=now;#if CAMPER_TEST_MODE
solarPower=220+80*sin(now/60000.0);battCurrent=(solarPower-90)/battVoltage;#endif
float ah=battCurrent*hours;if(ah>=0)chargedAh+=ah;else consumedAh+=-ah;battSoc=constrain(battSoc+(ah/config.batteryCapacityAh*100.0),0,100);battPower=abs(battVoltage*battCurrent);}
