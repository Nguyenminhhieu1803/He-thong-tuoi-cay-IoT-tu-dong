#pragma once
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include "ca_cert.h"

#ifndef WIFI_SSID
#define WIFI_SSID "Tang 4"
#endif

#ifndef WIFI_PASS
#define WIFI_PASS "88888888"
#endif

#ifndef MQTT_SERVER
#define MQTT_SERVER "m6d3c7dc.ala.asia-southeast1.emqxsl.com"
#endif

#ifndef MQTT_PORT
#define MQTT_PORT 8883
#endif

#ifndef MQTT_USER
#define MQTT_USER "esp32_client"
#endif

#ifndef MQTT_PASS
#define MQTT_PASS "1"
#endif

static WiFiClientSecure wifiSecureClient;
static PubSubClient mqttClient(wifiSecureClient);

using MqttUserCallback = void(*)(char*, byte*, unsigned int);
static MqttUserCallback userMqttCb = nullptr;

inline void mqtt_internal_cb(char* topic, byte* payload, unsigned int len) {
  if (userMqttCb) userMqttCb(topic, payload, len);
}

inline void wifi_setup() {
  Serial.print("WiFi connecting");
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(300);
    if (millis() - t0 > 30000) break;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi OK: " + WiFi.localIP().toString());
  } else {
    Serial.println("\nWiFi FAIL");
  }
}

inline void mqtt_setup() {
  extern const char ca_cert[];
  wifiSecureClient.setCACert(ca_cert);

  mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
  mqttClient.setCallback(mqtt_internal_cb);
}

inline void mqtt_reconnect() {
  if (mqttClient.connected()) return;

  Serial.print("MQTT connecting... ");

  if (mqttClient.connect("esp32_client_01", MQTT_USER, MQTT_PASS)) {
    Serial.println("OK");

    mqttClient.subscribe("iot/esp32/cmd/pump");
    mqttClient.subscribe("iot/esp32/cmd/buzzer");
    mqttClient.subscribe("iot/esp32/cmd/lcd");
    mqttClient.subscribe("iot/esp32/cmd/#");  

  } else {
    Serial.printf("FAILED rc=%d\n", mqttClient.state());
  }
}

inline void mqtt_loop_once() {
  if (!mqttClient.connected()) mqtt_reconnect();
  mqttClient.loop();
}

inline bool mqtt_publish(const char* topic, const char* payload) {
  return mqttClient.publish(topic, payload);
}

inline void register_user_mqtt_cb(MqttUserCallback cb) {
  userMqttCb = cb;
}
