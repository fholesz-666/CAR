#include <Arduino.h>
#include "config.h"
#include "automation.h"
extern bool doorOpen;extern float luxValue,tInterior;void setLight(const String&,bool,int);extern bool fanOn;extern int fanSpeed;extern String fanDirection;
static uint32_t doorUntil=0;
void automationSetup(){}
void automationLoop(){if(config.automation.doorLight&&doorOpen&&luxValue<config.automation.darkLux){setLight("main",true,config.automation.doorBrightness);doorUntil=millis()+config.automation.doorSeconds*1000UL;}if(doorUntil&&millis()>doorUntil){setLight("main",false,-1);doorUntil=0;}if(tInterior>config.automation.fanTemp){fanOn=true;fanSpeed=65;fanDirection="outside";}}
