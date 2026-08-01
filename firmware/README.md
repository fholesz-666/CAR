# ESP32 Camper Smart Controller — Arduino IDE

Firmware byl převeden z PlatformIO projektu na projekt kompatibilní s Arduino IDE bez změny funkčního cíle. Otevřete soubor:

```text
firmware/CamperSmartController/CamperSmartController.ino
```

Arduino IDE zkompiluje `.ino` společně se všemi `.h/.cpp` soubory ve stejné složce.

## Nastavení Arduino IDE

1. Nainstalujte ESP32 board package v **Boards Manager**: `esp32 by Espressif Systems`.
2. Vyberte desku **ESP32 Dev Module** nebo odpovídající ESP32 DevKit.
3. Doporučené volby: `Upload Speed 921600`, `Partition Scheme Default 4MB with spiffs`, `CPU 240 MHz`.
4. Nainstalujte knihovny uvedené v `CamperSmartController/libraries.txt`.
5. Nahrajte firmware přes USB. Další aktualizace lze provádět přes WiFi pomocí ArduinoOTA.

## Runtime konfigurace bez rekompilace

GPIO mapa, WiFi, MQTT, OTA heslo a automatizace jsou uloženy v NVS přes `Preferences`. Výchozí GPIO odpovídají původnímu návrhu, ale lze je změnit přes REST nebo MQTT:

```bash
curl -X POST http://camper-controller.local/api/config \
  -H 'content-type: application/json' \
  -d '{"network":{"ssid":"VanWiFi","password":"secret","mqttHost":"192.168.1.10"},"pins":{"lightMain":25,"relayPump":33}}'
```

Po změně pinů proveďte restart ESP32, aby se znovu inicializovalo PWM, relé a sběrnice.

## Webová konfigurace a recovery AP

Pokud není uložená WiFi nebo se ESP32 nepřipojí do 12 sekund, spustí recovery AP:

- SSID: `CamperController-Setup`
- Heslo: `camper1234`
- Web: `http://192.168.4.1/`

REST endpointy:

- `GET /api/status` nebo `/api/state` — jednotná JSON struktura celého systému.
- `GET /api/config` — WiFi/MQTT/GPIO konfigurace bez hesla.
- `POST /api/config` — uloží WiFi/MQTT/GPIO konfiguraci do NVS.
- `GET /api/logs` — chybové a provozní logy.
- `POST /api/light/main`, `POST /api/fan`, `POST /api/device` — ovládání zařízení.

## OTA aktualizace

Firmware používá `ArduinoOTA`. Hostname je výchozí `camper-controller`, heslo `camper-ota` a obojí lze změnit přes `/api/config`. V Arduino IDE zvolte síťový port zařízení a nahrajte sketch přes WiFi.

## MQTT

Firmware publikuje jednu kanonickou strukturu na:

- `camper/status`
- `camper/state`

Dále publikuje konfiguraci na `camper/config/state` a přijímá:

- `camper/light/<main|kitchen|bed|outside>/set`
- `camper/climate/fan/set`
- `camper/config/set`

## Logování

`Logger.cpp` zapisuje každý záznam na Serial a drží kruhový buffer posledních zpráv dostupný přes `/api/logs` i uvnitř `/api/status`.
