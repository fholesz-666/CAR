#include "Sensors.h"
#include "Config.h"
#include "State.h"
#include "Logger.h"
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>

static OneWire* oneWire = nullptr;
static DallasTemperature* dallas = nullptr;

static long readDistanceCm() { digitalWrite(config.pins.tankTrig, LOW); delayMicroseconds(2); digitalWrite(config.pins.tankTrig, HIGH); delayMicroseconds(10); digitalWrite(config.pins.tankTrig, LOW); return pulseIn(config.pins.tankEcho, HIGH, 25000) / 58; }

void sensorsBegin() {
  pinMode(config.pins.door, INPUT_PULLUP); pinMode(config.pins.smokeAdc, INPUT); pinMode(config.pins.tankTrig, OUTPUT); pinMode(config.pins.tankEcho, INPUT);
  Wire.begin(config.pins.i2cSda, config.pins.i2cScl);
  oneWire = new OneWire(config.pins.ds18b20); dallas = new DallasTemperature(oneWire); dallas->begin();
  logMessage(LOG_INFO, "sensors", "sensors initialized");
}

void sensorsLoop() {
  static uint32_t last = 0; if (millis() - last < 2000) return; last = millis();
  state.sensors.doorOpen = digitalRead(config.pins.door) == LOW;
  state.sensors.smokeAlarm = analogRead(config.pins.smokeAdc) > 2600;
  if (config.testMode) { state.sensors.interior += random(-3, 4) * 0.04; state.sensors.outside += random(-3, 4) * 0.03; state.sensors.technical += random(-2, 3) * 0.03; state.sensors.lux = state.sensors.lux < 30 ? 18 : state.sensors.lux; return; }
  dallas->requestTemperatures();
  float t0 = dallas->getTempCByIndex(0); if (t0 > -100) state.sensors.interior = t0; else logMessage(LOG_WARN, "sensors", "DS18B20 index 0 not available");
  float t1 = dallas->getTempCByIndex(1); if (t1 > -100) state.sensors.outside = t1;
  float t2 = dallas->getTempCByIndex(2); if (t2 > -100) state.sensors.fridge = t2;
  float t3 = dallas->getTempCByIndex(3); if (t3 > -100) state.sensors.technical = t3;
  long cm = readDistanceCm(); if (cm > 0) state.water.freshPercent = constrain(map(cm, 38, 4, 0, 100), 0, 100); else logMessage(LOG_WARN, "water", "ultrasonic timeout");
}
