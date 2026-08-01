# Campervan Smart Control System

Kompletní monorepo pro chytrou obytnou dodávku:

- `src/` React + TypeScript tabletová aplikace s prémiovým dark UI.
- `firmware/CamperSmartController/` Arduino IDE firmware pro ESP32 s MQTT, REST, NVS konfigurací, OTA aktualizacemi a automatizací.
- `camper-simulator/` lokální simulátor ESP32 elektroniky s embedded MQTT brokerem a webovým panelem.
- `docs/ARCHITECTURE.md` návrh databáze, jednotné JSON struktury, komunikace a rozhraní.

## Tablet app
```bash
npm install
npm run dev
npm run build
```

## ESP32 firmware v Arduino IDE
1. Otevřete `firmware/CamperSmartController/CamperSmartController.ino`.
2. Nainstalujte knihovny z `firmware/CamperSmartController/libraries.txt`.
3. Vyberte ESP32 Dev Module / ESP32 DevKit a nahrajte sketch.
4. WiFi, MQTT, OTA a GPIO změňte runtime přes `/api/config`, bez úprav kódu.

## Lokální test bez hardware
```bash
cd camper-simulator
npm install
npm start
```
Nastavte aplikaci na MQTT WebSocket `ws://localhost:9001` nebo REST `http://localhost:8080/api/status`.
