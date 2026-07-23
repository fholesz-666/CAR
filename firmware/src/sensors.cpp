#include <Arduino.h>
#include <ArduinoJson.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include "pins.h"
#include "sensors.h"
OneWire oneWire(PIN_DS18B20);DallasTemperature dallas(&oneWire);float tInterior=22,tOutside=18,tFridge=4,tTech=27;bool doorOpen=false,smokeAlarm=false;float luxValue=20,pitch=2,roll=1;int freshPct=70,wastePct=25;
long readDistanceCm(){digitalWrite(PIN_TANK_TRIG,LOW);delayMicroseconds(2);digitalWrite(PIN_TANK_TRIG,HIGH);delayMicroseconds(10);digitalWrite(PIN_TANK_TRIG,LOW);return pulseIn(PIN_TANK_ECHO,HIGH,25000)/58;}
String sensorsJson(){JsonDocument d;d["temperatures"]["interior"]=tInterior;d["temperatures"]["outside"]=tOutside;d["temperatures"]["fridge"]=tFridge;d["temperatures"]["technical"]=tTech;d["doorOpen"]=doorOpen;d["smokeAlarm"]=smokeAlarm;d["lux"]=luxValue;d["gyro"]["pitch"]=pitch;d["gyro"]["roll"]=roll;String s;serializeJson(d,s);return s;}
void sensorsSetup(){pinMode(PIN_DOOR,INPUT_PULLUP);pinMode(PIN_SMOKE_ADC,INPUT);pinMode(PIN_TANK_TRIG,OUTPUT);pinMode(PIN_TANK_ECHO,INPUT);Wire.begin(PIN_I2C_SDA,PIN_I2C_SCL);dallas.begin();}
void sensorsLoop(){static uint32_t last=0;if(millis()-last<2000)return;last=millis();#if CAMPER_TEST_MODE
tInterior+=random(-3,4)*0.05;tOutside+=random(-2,3)*0.05;#else
dallas.requestTemperatures();tInterior=dallas.getTempCByIndex(0);tOutside=dallas.getTempCByIndex(1);tFridge=dallas.getTempCByIndex(2);tTech=dallas.getTempCByIndex(3);freshPct=constrain(map(readDistanceCm(),38,4,0,100),0,100);#endif
doorOpen=digitalRead(PIN_DOOR)==LOW;smokeAlarm=analogRead(PIN_SMOKE_ADC)>2600;}
