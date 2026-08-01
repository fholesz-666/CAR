#pragma once
#include <Arduino.h>
void lightsBegin();
void lightsLoop();
void setLight(const String& id, bool on, int brightness = -1);
void setRgbw(uint8_t r, uint8_t g, uint8_t b, uint8_t w, uint8_t brightness);
void applyDevices();
