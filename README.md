# Campervan Smart Control System

Kompletní monorepo pro chytrou obytnou dodávku:

- `src/` React + TypeScript tabletová aplikace s prémiovým dark UI.
- `firmware/` ESP32 PlatformIO firmware s MQTT, REST, NVS konfigurací a automatizací.
- `camper-simulator/` lokální simulátor ESP32 elektroniky s embedded MQTT brokerem a webovým panelem.
- `docs/ARCHITECTURE.md` návrh databáze, komunikace a rozhraní.

## Tablet app
```bash
npm install
npm run dev
npm run build
```

## Lokální test bez hardware
```bash
cd camper-simulator
npm install
npm start
```
Nastavte aplikaci na MQTT WebSocket `ws://localhost:9001` nebo REST `http://localhost:8080/api/status`.
