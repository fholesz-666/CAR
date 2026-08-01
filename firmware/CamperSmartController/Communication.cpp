#include "Communication.h"
#include "Config.h"
#include "State.h"
#include "Lights.h"
#include "Logger.h"
#include <WiFi.h>
#include <WebServer.h>
#include <PubSubClient.h>
#include <ArduinoOTA.h>
#include <ArduinoJson.h>

static WiFiClient wifiClient;
static PubSubClient mqtt(wifiClient);
static WebServer server(80);

static void sendJson(const String& body) { server.sendHeader("Access-Control-Allow-Origin", "*"); server.send(200, "application/json", body); }
static String docToString(JsonDocument& doc) { String out; serializeJson(doc, out); return out; }

static void connectWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(config.network.hostname.c_str());
  if (config.network.ssid.length()) WiFi.begin(config.network.ssid.c_str(), config.network.password.c_str());
  uint32_t start = millis(); while (config.network.ssid.length() && WiFi.status() != WL_CONNECTED && millis() - start < 12000) { delay(250); Serial.print('.'); }
  if (WiFi.status() == WL_CONNECTED) { logMessage(LOG_INFO, "wifi", "connected: " + WiFi.localIP().toString()); return; }
  WiFi.mode(WIFI_AP_STA); WiFi.softAP("CamperController-Setup", "camper1234"); logMessage(LOG_WARN, "wifi", "setup AP started at " + WiFi.softAPIP().toString());
}

static void setupOta() {
  ArduinoOTA.setHostname(config.network.hostname.c_str()); ArduinoOTA.setPassword(config.network.otaPassword.c_str());
  ArduinoOTA.onStart([](){ logMessage(LOG_INFO, "ota", "update started"); });
  ArduinoOTA.onEnd([](){ logMessage(LOG_INFO, "ota", "update finished"); });
  ArduinoOTA.onError([](ota_error_t error){ logMessage(LOG_ERROR, "ota", "update error " + String((int)error)); });
  ArduinoOTA.begin(); logMessage(LOG_INFO, "ota", "ArduinoOTA enabled");
}

static void handleConfigPost() {
  JsonDocument doc; DeserializationError err = deserializeJson(doc, server.arg("plain"));
  if (err) { logMessage(LOG_ERROR, "api", "invalid config JSON"); server.send(400, "application/json", "{\"ok\":false,\"error\":\"invalid_json\"}"); return; }
  updateConfigFromJson(doc.as<JsonVariantConst>()); saveConfig(); sendJson("{\"ok\":true,\"restartRequiredForPins\":true}");
}

static void setupApi() {
  server.on("/", [](){ server.send(200, "text/html", "<h1>Camper Controller</h1><p>Use /api/status, /api/config, /api/logs. POST /api/config to set WiFi/MQTT/GPIO.</p>"); });
  server.on("/api/status", [](){ sendJson(unifiedStateJson()); });
  server.on("/api/state", [](){ sendJson(unifiedStateJson()); });
  server.on("/api/logs", [](){ JsonDocument doc; writeLogsJson(doc["logs"].to<JsonArray>()); sendJson(docToString(doc)); });
  server.on("/api/config", HTTP_GET, [](){ JsonDocument doc; writeConfigJson(doc); sendJson(docToString(doc)); });
  server.on("/api/config", HTTP_POST, handleConfigPost);
  server.on("/api/light/main", HTTP_POST, [](){ JsonDocument doc; deserializeJson(doc, server.arg("plain")); setLight("main", doc["on"] | true, doc["brightness"] | -1); sendJson(unifiedStateJson()); });
  server.on("/api/fan", HTTP_POST, [](){ JsonDocument doc; deserializeJson(doc, server.arg("plain")); state.fan.on = doc["on"] | true; state.fan.speed = doc["speed"] | state.fan.speed; state.fan.direction = String((const char*)(doc["direction"] | state.fan.direction.c_str())); sendJson(unifiedStateJson()); });
  server.on("/api/device", HTTP_POST, [](){ JsonDocument doc; deserializeJson(doc, server.arg("plain")); String id = doc["id"] | ""; bool on = doc["on"] | false; if (id == "pump") state.devices.pump = on; if (id == "boiler") state.devices.boiler = on; if (id == "wasteHeat") state.devices.wasteHeat = on; sendJson(unifiedStateJson()); });
  server.begin(); logMessage(LOG_INFO, "api", "REST server started");
}

static void mqttCallback(char* topic, byte* payload, unsigned int length) {
  JsonDocument doc; if (deserializeJson(doc, payload, length)) { logMessage(LOG_ERROR, "mqtt", "invalid JSON on " + String(topic)); return; }
  String t(topic);
  if (t.startsWith("camper/light/") && t.endsWith("/set")) { String id = t.substring(13, t.length() - 4); setLight(id, doc["on"] | true, doc["brightness"] | -1); }
  if (t == "camper/climate/fan/set") { state.fan.on = doc["on"] | true; state.fan.speed = doc["speed"] | state.fan.speed; state.fan.direction = String((const char*)(doc["direction"] | state.fan.direction.c_str())); }
  if (t == "camper/config/set") { updateConfigFromJson(doc.as<JsonVariantConst>()); saveConfig(); }
}

static void ensureMqtt() {
  if (mqtt.connected() || WiFi.status() != WL_CONNECTED) return;
  mqtt.setServer(config.network.mqttHost.c_str(), config.network.mqttPort);
  mqtt.setCallback(mqttCallback);
  String clientId = config.network.hostname + "-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  if (mqtt.connect(clientId.c_str())) { mqtt.subscribe("camper/light/+/set"); mqtt.subscribe("camper/climate/fan/set"); mqtt.subscribe("camper/config/set"); logMessage(LOG_INFO, "mqtt", "connected"); }
  else logMessage(LOG_WARN, "mqtt", "connect failed rc=" + String(mqtt.state()));
}

static void publishState() {
  String payload = unifiedStateJson();
  mqtt.publish("camper/status", payload.c_str(), true);
  mqtt.publish("camper/state", payload.c_str(), true);
  JsonDocument cfg; writeConfigJson(cfg); String cfgStr; serializeJson(cfg, cfgStr); mqtt.publish("camper/config/state", cfgStr.c_str(), true);
}

void communicationBegin() { connectWifi(); setupOta(); setupApi(); mqtt.setBufferSize(4096); }

void communicationLoop() {
  if (WiFi.status() != WL_CONNECTED && WiFi.getMode() == WIFI_STA) connectWifi();
  ArduinoOTA.handle(); server.handleClient(); ensureMqtt(); mqtt.loop();
  static uint32_t lastPublish = 0; if (mqtt.connected() && millis() - lastPublish > 2000) { lastPublish = millis(); publishState(); }
}
