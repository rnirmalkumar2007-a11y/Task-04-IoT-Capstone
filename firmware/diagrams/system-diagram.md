# IoT System Diagram

```mermaid
flowchart TD
    A[DHT11 Sensor] -->|Temperature and Humidity| B[ESP32]
    B -->|Wi-Fi / MQTT| C[MQTT Broker]
    C --> D[Node-RED]
    D --> E[Dashboard - Gauges and Charts]
    F[USB 5V Power Supply] --> B
```

## Working
The DHT11 sensor measures temperature and humidity.
The ESP32 sends the readings through Wi-Fi using MQTT.
Node-RED receives the data and displays it on the dashboard.
