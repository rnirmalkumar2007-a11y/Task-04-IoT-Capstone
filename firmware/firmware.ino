#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include "secrets.h"

#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);
WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

unsigned long lastRead = 0;
unsigned long lastWiFiRetry = 0;
unsigned long lastMQTTRetry = 0;

void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  mqtt.setServer(MQTT_HOST, 1883);
}

void loop() {
  unsigned long now = millis();

  if (WiFi.status() != WL_CONNECTED) {
    if (now - lastWiFiRetry >= 10000) {
      lastWiFiRetry = now;
      WiFi.reconnect();
    }
    return;
  }

  if (!mqtt.connected()) {
    if (now - lastMQTTRetry >= 5000) {
      lastMQTTRetry = now;
      mqtt.connect("ESP32Monitor");
    }
    return;
  }

  mqtt.loop();

  if (now - lastRead >= 5000) {
    lastRead = now;

    float t = dht.readTemperature();
    float h = dht.readHumidity();

    if (isnan(t) || isnan(h)) {
      Serial.println("Sensor read failed");
      return;
    }

    char payload[80];
    snprintf(payload, sizeof(payload),
             "{\"temperature\":%.1f,\"humidity\":%.1f}",
             t, h);

    mqtt.publish("iot/room", payload);
    Serial.println(payload);
  }
}
