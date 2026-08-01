#include "Logger.h"

struct LogEntry { uint32_t time; LogLevel level; String source; String message; };
static constexpr uint8_t LOG_CAPACITY = 30;
static LogEntry entries[LOG_CAPACITY];
static uint8_t nextEntry = 0;
static uint8_t entryCount = 0;

const char* logLevelName(LogLevel level) {
  switch (level) { case LOG_WARN: return "warn"; case LOG_ERROR: return "error"; default: return "info"; }
}

void logBegin() { Serial.begin(115200); delay(100); Serial.println(); Serial.println("Camper controller booting"); }

void logMessage(LogLevel level, const String& source, const String& message) {
  entries[nextEntry] = { millis(), level, source, message };
  nextEntry = (nextEntry + 1) % LOG_CAPACITY;
  if (entryCount < LOG_CAPACITY) entryCount++;
  Serial.printf("[%lu] %-5s %-12s %s\n", millis(), logLevelName(level), source.c_str(), message.c_str());
}

void writeLogsJson(JsonArray logs) {
  for (uint8_t i = 0; i < entryCount; i++) {
    uint8_t idx = (nextEntry + LOG_CAPACITY - entryCount + i) % LOG_CAPACITY;
    JsonObject o = logs.add<JsonObject>();
    o["ms"] = entries[idx].time;
    o["level"] = logLevelName(entries[idx].level);
    o["source"] = entries[idx].source;
    o["message"] = entries[idx].message;
  }
}
