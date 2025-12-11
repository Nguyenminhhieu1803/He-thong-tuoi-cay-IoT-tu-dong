#pragma once
#include <Arduino.h>

#ifndef PIN_BUZZER
#define PIN_BUZZER 15   
#endif

//   BUZZER BASIC CONTROL

inline void buzzer_init() {
    pinMode(PIN_BUZZER, OUTPUT);
    digitalWrite(PIN_BUZZER, LOW);
}

inline void buzzer_on() {
    digitalWrite(PIN_BUZZER, HIGH);
}

inline void buzzer_off() {
    digitalWrite(PIN_BUZZER, LOW);
}

// Beep 1 lần (blocking)
inline void buzzer_beep(int duration_ms = 150) {
    digitalWrite(PIN_BUZZER, HIGH);
    delay(duration_ms);
    digitalWrite(PIN_BUZZER, LOW);
}

// Beep nhiều lần (blocking)
inline void buzzer_beep_multi(int times = 3, int duration_ms = 120, int pause_ms = 80) {
    for (int i = 0; i < times; i++) {
        buzzer_on();
        delay(duration_ms);
        buzzer_off();
        delay(pause_ms);
    }
}

//    MQTT CONTROL (OPTIONAL)

inline void buzzer_handle_mqtt(char* topic, byte* payload, unsigned int len) {
    String t = String(topic);
    String msg;

    for (unsigned int i = 0; i < len; i++) msg += (char)payload[i];

    // ---- CHECK TOPIC ĐÚNG ----
    if (t == "iot/esp32/cmd/buzzer") {

        if (msg == "on") {
            buzzer_on();
        }
        else if (msg == "off") {
            buzzer_off();
        }
        else if (msg == "beep") {
            buzzer_beep(150);
        }
        else if (msg.startsWith("beep:")) {
            int d = msg.substring(5).toInt();
            buzzer_beep(d);
        }
        else if (msg == "multi") {
            buzzer_beep_multi(3);
        }

        Serial.println(String("[BUZZER] command = ") + msg);
    }
}

