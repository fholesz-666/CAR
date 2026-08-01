# Camper Simulator

Simuluje ESP32 jednotku, senzory, baterii LiFePO4 12V 314Ah, solár 2×350Wp, světla, relé, ventilátor, vodní nádrže, kouřový senzor a gyro. Stav publikuje ve stejné kanonické struktuře `camper.state.v1` jako firmware.

## Spuštění
```bash
cd camper-simulator
npm install
npm start
```

- UI: http://localhost:8080
- MQTT TCP: `mqtt://localhost:1883`
- MQTT WebSocket pro tablet: `ws://localhost:9001`

## REST
- `GET /api/status` nebo `/api/state` — kompletní stav.
- `GET /api/config` — simulovaná WiFi/MQTT/GPIO konfigurace.
- `POST /api/config` — změní konfiguraci simulátoru.
- `GET /api/logs` — log událostí.

## Testovací příkazy
```bash
mosquitto_pub -h localhost -t camper/light/main/set -m '{"on":true,"brightness":70}'
mosquitto_pub -h localhost -t camper/climate/fan/set -m '{"on":true,"speed":50,"direction":"outside"}'
mosquitto_pub -h localhost -t camper/config/set -m '{"network":{"mqttHost":"localhost"}}'
curl -X POST localhost:8080/api/scenario/Noc
curl -X POST localhost:8080/api/door -H 'content-type: application/json' -d '{"open":true}'
```

## Scénáře
1. Letní den: solar 80 %, baterie se nabíjí.
2. Noc: solar 0 %, aktivní noční automatika.
3. Deštivý den: solar 10 %, typické vybíjení.
4. Nouzový stav: baterie 10 %, čistá voda 5 %, odpad 95 %.
