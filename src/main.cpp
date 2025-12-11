#include <Arduino.h>
#include "DHT.h"

#include "buzzer_control.h" 
#include "ca_cert.h"  
#include "lcd_display.h"   
#include "pump_control.h"
#include "wifi_mqtt.h"

void buzzer_beep(int duration_ms);
bool buzzer_state = false; 
unsigned long lastSend = 0;
const unsigned long SEND_INTERVAL = 1500;   

DHT dht(PIN_DHT, DHT11);

void userMqttCallback(char* topic, byte* payload, unsigned int len) {
    // truyền dữ liệu đến từng module
    pump_handle_mqtt(topic, payload, len);
    buzzer_handle_mqtt(topic, payload, len);
}

const int SOIL_DRY = 3000;   
const int SOIL_WET = 1000;   

void setup() {
    Serial.begin(115200);
    delay(200);

    pinMode(PIN_WATER, INPUT);     
    pinMode(PIN_SOIL_A, INPUT);    
    pinMode(PIN_SOIL_D, INPUT);    

    buzzer_init();
    pump_init();

    pump_forced_on = false;
    pump_forced_off = false;
    pump_auto_until_ms = 0;
    pump_set(false);  

    lcd_init_display();
    dht.begin();

    wifi_setup();
    register_user_mqtt_cb(userMqttCallback);
    mqtt_setup();
    mqtt_reconnect();    

    buzzer_beep(150);
}

void loop() {
    mqtt_loop_once();    
    pump_loop();        

    unsigned long now = millis();
    if (now - lastSend >= SEND_INTERVAL) {
        lastSend = now;

        float hum  = dht.readHumidity();
        float temp = dht.readTemperature();
        int soil_a_raw = analogRead(PIN_SOIL_A);
        int soil_d = digitalRead(PIN_SOIL_D);
        int water = analogRead(PIN_WATER);  

        if (water < 500) { 
            if (!buzzer_state) {
                buzzer_on();
                buzzer_state = true;
            }
        } else {
            if (buzzer_state) {
                buzzer_off();
                buzzer_state = false;
            }
        }

        int soil_percent = map(soil_a_raw, SOIL_DRY, SOIL_WET, 0, 100);
        soil_percent = constrain(soil_percent, 0, 100);  

        if (!pump_forced_on && !pump_forced_off && pump_auto_until_ms == 0) {
            if (soil_a_raw < 2000) {  
                pump_on_for(10000);   
                buzzer_beep(100);     
            }
        }

        lcd_show_status(temp, hum, soil_percent, pump_output);

        char json[256];
        snprintf(json, sizeof(json),
            "{\"temp\":%.1f,\"hum\":%.1f,"
            "\"soil_percent\":%d,\"soil_state\":%d,"
            "\"water\":%d,\"pump\":%d}",
            temp, hum, soil_percent, soil_d, water,
            pump_output ? 1 : 0
        );

        mqtt_publish("iot/esp32/data", json);
        Serial.println(json);
    }
}
