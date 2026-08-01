#include "Lights.h"
#include "Config.h"
#include "State.h"
#include "Logger.h"
#include <Adafruit_NeoPixel.h>

static Adafruit_NeoPixel* strip = nullptr;
static constexpr uint16_t PWM_FREQ = 5000;
static constexpr uint8_t PWM_RES = 10;

static LightState* lightById(const String& id, uint8_t& channel, uint8_t& gpio) {
  if (id == "kitchen") { channel = 1; gpio = config.pins.lightKitchen; return &state.kitchenLight; }
  if (id == "bed") { channel = 2; gpio = config.pins.lightBed; return &state.bedLight; }
  if (id == "outside") { channel = 3; gpio = config.pins.lightOutside; return &state.outsideLight; }
  channel = 0; gpio = config.pins.lightMain; return &state.mainLight;
}

static void attachPwm(uint8_t channel, uint8_t gpio) { ledcSetup(channel, PWM_FREQ, PWM_RES); ledcAttachPin(gpio, channel); }
static void writeLightPwm(uint8_t channel, const LightState& light) { uint8_t b = light.on ? max(light.brightness, light.minBrightness) : 0; ledcWrite(channel, map(b, 0, 100, 0, 1023)); }

void lightsBegin() {
  attachPwm(0, config.pins.lightMain); attachPwm(1, config.pins.lightKitchen); attachPwm(2, config.pins.lightBed); attachPwm(3, config.pins.lightOutside);
  pinMode(config.pins.relayBoiler, OUTPUT); pinMode(config.pins.relayWasteHeat, OUTPUT); pinMode(config.pins.relayPump, OUTPUT);
  pinMode(config.pins.fanDir1, OUTPUT); pinMode(config.pins.fanDir2, OUTPUT); attachPwm(4, config.pins.fanPwm);
  strip = new Adafruit_NeoPixel(30, config.pins.rgbwStrip, NEO_GRBW + NEO_KHZ800); strip->begin(); strip->show();
  setLight("main", state.mainLight.on, state.mainLight.brightness); setLight("kitchen", state.kitchenLight.on, state.kitchenLight.brightness); setLight("bed", state.bedLight.on, state.bedLight.brightness); setLight("outside", state.outsideLight.on, state.outsideLight.brightness);
  applyDevices(); logMessage(LOG_INFO, "lights", "outputs initialized from runtime GPIO config");
}

void setLight(const String& id, bool on, int brightness) { uint8_t ch, gpio; LightState* light = lightById(id, ch, gpio); light->on = on; if (brightness >= 0) light->brightness = constrain(brightness, 0, 100); writeLightPwm(ch, *light); logMessage(LOG_INFO, "lights", id + "=" + (on ? "on" : "off") + " brightness=" + String(light->brightness)); }

void setRgbw(uint8_t r, uint8_t g, uint8_t b, uint8_t w, uint8_t brightness) { if (!strip) return; strip->setBrightness(brightness); for (uint16_t i = 0; i < strip->numPixels(); i++) strip->setPixelColor(i, strip->Color(r, g, b, w)); strip->show(); }

void applyDevices() {
  digitalWrite(config.pins.relayPump, state.devices.pump ? HIGH : LOW); digitalWrite(config.pins.relayBoiler, state.devices.boiler ? HIGH : LOW); digitalWrite(config.pins.relayWasteHeat, state.devices.wasteHeat ? HIGH : LOW);
  digitalWrite(config.pins.fanDir1, state.fan.direction == "inside" ? HIGH : LOW); digitalWrite(config.pins.fanDir2, state.fan.direction == "outside" ? HIGH : LOW); ledcWrite(4, state.fan.on ? map(state.fan.speed, 0, 100, 0, 1023) : 0);
}
void lightsLoop() { applyDevices(); }
