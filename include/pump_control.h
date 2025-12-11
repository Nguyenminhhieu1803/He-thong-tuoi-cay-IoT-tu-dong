  #pragma once
  #include <Arduino.h>
  #include "wifi_mqtt.h"

  //   PIN PUMP

  #ifndef PIN_PUMP
  #define PIN_PUMP 4    
  #endif

  //   MQTT TOPICS

  static const char* TOPIC_PUMP_CMD   = "iot/esp32/cmd/pump";
  static const char* TOPIC_PUMP_STATE = "iot/esp32/state/pump";
  static bool pump_output = false;         
  static bool pump_forced_on = false;     
  static bool pump_forced_off = false;      
  static unsigned long pump_auto_until_ms = 0; 

  inline void pump_init() {
      pinMode(PIN_PUMP, OUTPUT);
      digitalWrite(PIN_PUMP, LOW);
  }

  inline void pump_set(bool on) {
      pump_output = on;
      digitalWrite(PIN_PUMP, on ? HIGH : LOW);

      char buf[64];
      snprintf(buf, sizeof(buf), "{\"pump\":%d}", on ? 1 : 0);

      extern bool mqtt_publish(const char*, const char*);
      mqtt_publish(TOPIC_PUMP_STATE, buf);
  }

  inline void pump_on_for(unsigned long duration_ms) {
      pump_auto_until_ms = millis() + duration_ms;
      pump_set(true);
  }

  inline void pump_loop() {

      if (pump_forced_on) {
          pump_set(true);
          return;
      }

      if (pump_forced_off) {
          pump_set(false);
          return;
      }

      if (pump_auto_until_ms > 0) {
          if (millis() <= pump_auto_until_ms) {
              pump_set(true);
          } else {
              pump_set(false);
              pump_auto_until_ms = 0;
          }
          return;
      }
  }

  inline void pump_handle_mqtt(char* topic, byte* payload, unsigned int len) {
      String t = String(topic);
      String msg = "";

      for (unsigned int i = 0; i < len; i++)
          msg += (char)payload[i];

      if (t == TOPIC_PUMP_CMD) {

          if (msg == "ON") {
              pump_forced_on = true;
              pump_forced_off = false;
          }
          else if (msg == "OFF") {
              pump_forced_off = true;
              pump_forced_on = false;
          }
          else if (msg.startsWith("AUTO:")) {
              unsigned long ms = msg.substring(5).toInt();
              pump_forced_on = false;
              pump_forced_off = false;
              pump_on_for(ms);
          }
      }
  }
