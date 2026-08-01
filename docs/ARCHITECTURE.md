# Campervan Smart Control System

## Architektura
- **Tablet app**: React + TypeScript, dark-mode UI pro 10–12" dotykový displej, lokální provoz přes REST/MQTT.
- **ESP32 firmware**: Arduino IDE / ESP32 Arduino core, modulární `.h/.cpp` soubory ve složce `firmware/CamperSmartController`.
- **Simulator**: Node.js embedded MQTT broker + REST + webový ovládací panel. Publikuje stejnou kanonickou JSON strukturu jako firmware.

## Kanonická JSON struktura
Všechny stavové výstupy používají jeden formát `camper.state.v1`:

```json
{
  "schema": "camper.state.v1",
  "device": { "hostname": "camper-controller", "ip": "192.168.1.50", "wifi": true },
  "battery": { "voltage": 13.2, "current": -5.4, "power": 71, "soc": 82 },
  "solar": { "voltage": 38.4, "current": 7.2, "power": 276, "irradiance": 64 },
  "lights": { "main": { "on": true, "brightness": 60 } },
  "water": { "fresh": { "percent": 68, "liters": 82 }, "waste": { "percent": 24, "liters": 19 } },
  "fan": { "on": true, "speed": 42, "direction": "outside" },
  "sensors": { "doorOpen": false, "smokeAlarm": false },
  "logs": []
}
```

## Databáze konfigurace
Doporučený lokální model: IndexedDB v tabletu a NVS/JSON v ESP32.

```json
{
  "device_config": [{"id":"main_light","name":"Hlavní světlo","type":"pwm_light"}],
  "pin_map": [{"device":"main_light","pin":"GPIO25","module":"MOSFET PWM IN1","power":"12V"}],
  "sensor_calibration": [{"sensor":"fresh_water","min":4,"max":38,"unit":"cm"}],
  "automation_rules": [{"name":"Uvítací světlo","enabled":true}],
  "telemetry_history": [{"ts":"ISO-8601","battery_soc":82,"solar_power":276}]
}
```

## Runtime konfigurace ESP32
Konfigurace zařízení je oddělená od logiky. GPIO mapa a síťové údaje se mění přes `/api/config` nebo `camper/config/set`, ukládají se do NVS a po restartu inicializují hardware s novými piny.

## MQTT témata
- `camper/status` a `camper/state` — kompletní kanonický stav.
- `camper/config/state` — aktuální konfigurace bez hesla.
- `camper/config/set` — změna WiFi/MQTT/GPIO konfigurace.
- `camper/light/<main|kitchen|bed|outside>/set` — příkaz světla.
- `camper/climate/fan/set` — příkaz ventilátoru.

Příklad:
```json
{"on":true,"brightness":70}
```

## REST
Firmware i simulator používají kompatibilní endpointy:
- `GET /api/status` nebo `/api/state` — kompletní stav.
- `GET /api/config` — konfigurace a PIN mapa.
- `POST /api/config` — uloží konfiguraci.
- `GET /api/logs` — chyby a provozní logy.
- `POST /api/light/main` s tělem `{"brightness":80}`.
- `POST /api/fan` s tělem `{"speed":50,"direction":"outside"}`.
