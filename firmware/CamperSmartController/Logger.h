#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>

enum LogLevel { LOG_INFO, LOG_WARN, LOG_ERROR };

void logBegin();
void logMessage(LogLevel level, const String& source, const String& message);
void writeLogsJson(JsonArray logs);
const char* logLevelName(LogLevel level);
