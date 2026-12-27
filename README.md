# Task-04-IoT-Capstone
IoT Temperature and Humidity Monitoring System
# Task 04 – IoT Capstone Project

## Project Title
IoT Temperature and Humidity Monitoring System

## Objective
To collect temperature and humidity readings using an ESP32 and DHT11 sensor and display them on a Node-RED dashboard.

## Components Required
- ESP32
- DHT11 sensor
- Breadboard
- Jumper wires
- USB cable

## System Architecture
DHT11 Sensor → ESP32 → Wi-Fi / MQTT → MQTT Broker → Node-RED Dashboard

## Circuit Connection
| DHT11 | ESP32 |
|---|---|
| VCC | 3.3V |
| DATA | GPIO 4 |
| GND | GND |

## Working Principle
1. The DHT11 sensor measures temperature and humidity.
2. The ESP32 reads the sensor data every five seconds.
3. The ESP32 sends the data using MQTT over Wi-Fi.
4. Node-RED receives the data for dashboard display.

## Power Consideration
The ESP32 uses a USB 5V supply. The sensor is powered from the ESP32's 3.3V pin.

## Reliability
- Wi-Fi reconnection is attempted after disconnection.
- MQTT connection retries are included.
- Invalid sensor readings are skipped.

## Credentials
The example configuration is stored in `firmware/secrets.example.h`.

Copy it to `firmware/secrets.h` locally and enter the Wi-Fi credentials and MQTT broker IP address. Do not upload the real credentials to GitHub.

## How to Run
1. Install Arduino IDE and ESP32 board support.
2. Install DHT sensor library, Adafruit Unified Sensor and PubSubClient.
3. Connect the DHT11 sensor to the ESP32.
4. Configure the local `secrets.h` file.
5. Start an MQTT broker and Node-RED.
6. Install the FlowFuse Node-RED Dashboard package.
7. Import `dashboard/flows.json` into Node-RED and configure the broker.
8. Upload the firmware and check the dashboard.

## Project Files
- `firmware/firmware.ino` – ESP32 firmware
- `firmware/secrets.example.h` – Example configuration
- `firmware/diagrams/system-diagram.md` – System diagram
- `dashboard/flows.json` – Node-RED dashboard flow

## Testing Status
Firmware and dashboard configuration are prepared. End-to-end hardware testing is pending.
