# Campervan Smart Control System

## Architektura
- **Tablet app**: React + TypeScript, dark-mode UI pro 10–12\" dotykový displej, lokální provoz přes REST/MQTT.
- **ESP32 firmware**: PlatformIO/Arduino C++, modulární vrstvy `lights`, `sensors`, `battery`, `mqtt`, `api`, `automation`, `config`.
- **Simulator**: Node.js embedded MQTT broker + REST + webový ovládací panel. Publikuje stejná témata jako firmware.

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

## MQTT témata
- `camper/status` kompletní stav.
- `camper/light/<main|kitchen|bed|outside>/set` příkaz světla.
- `camper/light/<id>/state` stav světla.
- `camper/battery/state`, `camper/water/fresh`, `camper/water/waste`.
- `camper/climate/fan/set`, `camper/fan/state`, `camper/sensors/state`.

Příklad:
```json
{"on":true,"brightness":70}
```

## REST
Firmware i simulator používají kompatibilní endpointy:
- `GET /api/status`, `/api/battery`, `/api/lights`, `/api/water`, `/api/sensors`, `/api/pins`
- `POST /api/light/main` s tělem `{"brightness":80}`
- `POST /api/fan` s tělem `{"speed":50,"direction":"outside"}`
