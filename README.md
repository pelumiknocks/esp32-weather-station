# ESP32 IoT Weather Station

An ESP32 that measures temperature and humidity and makes the readings available two ways: on a local web page, and over MQTT to a phone dashboard that works from any network.

## Features

- Reads temperature and humidity from a DHT11 every 2 seconds
- Serves a live web page on the local network that refreshes every 2 seconds
- Publishes readings over MQTT, so a phone can view them on mobile data or any other network
- Retained MQTT messages, so the dashboard shows the latest reading as soon as it opens
- Non-blocking timing with `millis()`, so the web server and MQTT stay responsive between readings
- Skips failed sensor reads and keeps the last good value
- Reconnects to the MQTT broker automatically if the connection drops

## Hardware

| Part | Purpose |
|---|---|
| ESP32 development board | Microcontroller with Wi-Fi |
| DHT11 | Temperature and humidity sensor |
| Two 10 kΩ resistors in parallel (5 kΩ) | Pull-up on the data line (bare 4-pin DHT11 only) |
| Breadboard and jumper wires | Connections |

## Wiring

| DHT11 pin | ESP32 |
|---|---|
| 1 VDD | 3V3 |
| 2 DATA | GPIO4, with a 5 kΩ pull-up to 3V3 |
| 3 NC | Not connected |
| 4 GND | GND |

The pull-up goes to 3.3 V, not 5 V, because ESP32 pins are not 5 V tolerant. The DHT11 datasheet recommends 5 kΩ for short wires.

## How it works

```
DHT11 --> ESP32 --Wi-Fi--> Local web page (same network)
            |
            +--Internet--> MQTT broker (broker.hivemq.com) --> Phone dashboard (any network)
```

- **Web page.** The ESP32 runs a small HTTP server on port 80. A phone on the same Wi-Fi opens the ESP32's IP address to see the readings.
- **MQTT.** The ESP32 publishes each reading to a topic on a public broker. A phone app subscribes to the same topics. Both connect out to the broker, so they do not need to be on the same network.

| Topic | Payload |
|---|---|
| `pelumi/weather/temperature` | Temperature in °C, e.g. `27` |
| `pelumi/weather/humidity` | Relative humidity in %, e.g. `65` |

## Sensor limits (DHT11 datasheet)

| | Range | Accuracy |
|---|---|---|
| Temperature | 0 to 50 °C | ±2 °C |
| Humidity | 20 to 90 % RH | ±5 % RH |

Readings are whole numbers, and the sensor should be read no more than once per second.

## Setup

1. Install the ESP32 board package in Arduino IDE (Espressif Systems).
2. Install these libraries from Library Manager: **DHT sensor library** (Adafruit), **Adafruit Unified Sensor**, and **PubSubClient**.
3. In `esp32_weather_station.ino`, set your Wi-Fi name and password. The ESP32 only supports 2.4 GHz networks.
4. Select **ESP32 Dev Module**, upload, and open Serial Monitor at 115200 baud to see the IP address.
5. **Web page:** open the IP address in a browser on the same network.
6. **Phone dashboard:** in an MQTT app such as IoT MQTT Panel, connect to `broker.hivemq.com` on port 1883 (TCP) and add gauges for the two topics above.

## Notes

- `broker.hivemq.com` is a free public broker. Anyone who knows the topic names can read the data, so do not publish anything private.

## Future improvements

- Custom PCB in KiCad that takes the ESP32 dev board on header pins
- BME280 sensor for pressure and better accuracy
- Deep sleep for battery operation
