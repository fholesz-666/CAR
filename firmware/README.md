# ESP32 Camper Smart Controller firmware

## Zapojení
ESP32 DevKit je napájen DC/DC 12V → 5V, všechny GND jsou společné. PWM výstupy ovládají MOSFET moduly pro 12V LED pásky. Relé spínají boiler, vyhřívání odpadní nádrže a čerpadlo. I2C na GPIO21/22 sdílí INA228 a MPU6050.

## Knihovny
PlatformIO instaluje: ArduinoJson, PubSubClient, Adafruit NeoPixel, OneWire, DallasTemperature, Adafruit MPU6050 a Adafruit INA228.

## Soubory
- `include/pins.h`: výchozí GPIO mapa.
- `src/config.cpp`: NVS konfigurace WiFi/MQTT a jas hlavního světla.
- `src/api.cpp`: REST API.
- `src/mqtt.cpp`: MQTT JSON zprávy.
- `src/automation.cpp`: pravidla dveře/tma a ventilátor při teplotě.

## Test bez hardware
V `platformio.ini` je `-D CAMPER_TEST_MODE=1`, takže senzory a solár generují bezpečná simulační data.

## Build/upload
```bash
cd firmware
pio run
pio run -t upload
```
