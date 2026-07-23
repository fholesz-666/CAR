#include <Arduino.h>
#include <ArduinoJson.h>
#include <Adafruit_NeoPixel.h>
#include "pins.h"
#include "config.h"
#include "lights.h"
static Adafruit_NeoPixel strip(30,PIN_RGBW_STRIP,NEO_GRBW+NEO_KHZ800);static const int freq=5000,res=10;
static void setupPwm(int ch,int pin){ledcSetup(ch,freq,res);ledcAttachPin(pin,ch);}static void writePwm(int ch,LightConfig &l){uint8_t b=l.on?max(l.brightness,l.minBrightness):0;ledcWrite(ch,map(b,0,100,0,1023));}
void setLight(const String&id,bool on,int brightness){LightConfig*l=&config.main;int ch=0;if(id=="kitchen"){l=&config.kitchen;ch=1;}else if(id=="bed"){l=&config.bed;ch=2;}else if(id=="outside"){l=&config.outside;ch=3;}l->on=on;if(brightness>=0)l->brightness=constrain(brightness,0,100);writePwm(ch,*l);saveConfig();}
String lightsJson(){JsonDocument d;auto add=[&](const char*n,LightConfig&l){d[n]["on"]=l.on;d[n]["brightness"]=l.brightness;};add("main",config.main);add("kitchen",config.kitchen);add("bed",config.bed);add("outside",config.outside);String s;serializeJson(d,s);return s;}
void setRgbw(uint8_t r,uint8_t g,uint8_t b,uint8_t w,uint8_t brightness){strip.setBrightness(brightness);for(int i=0;i<strip.numPixels();i++)strip.setPixelColor(i,strip.Color(r,g,b,w));strip.show();}
void lightsSetup(){setupPwm(0,PIN_LIGHT_MAIN);setupPwm(1,PIN_LIGHT_KITCHEN);setupPwm(2,PIN_LIGHT_BED);setupPwm(3,PIN_LIGHT_OUTSIDE);strip.begin();strip.show();writePwm(0,config.main);writePwm(1,config.kitchen);writePwm(2,config.bed);writePwm(3,config.outside);}void lightsLoop(){}
