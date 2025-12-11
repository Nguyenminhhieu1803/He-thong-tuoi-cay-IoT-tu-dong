# Hệ thống tưới cây IoT tự động

## 1. Mục tiêu dự án
Hệ thống tưới cây IoT tự động được thiết kế nhằm:  
- Tiết kiệm nước bằng cách tự động tưới cây theo độ ẩm đất.  
- Giám sát từ xa thông qua Node-RED dashboard.  
- Cảnh báo khi hết nước bằng buzzer.  
- Lưu dữ liệu độ ẩm, nhiệt độ để phân tích và tối ưu tưới.  
- Cho phép điều khiển bật/tắt bơm và cảnh báo từ xa.

---

## 2. Tính năng chính
- Tự động bật/tắt bơm nước dựa trên độ ẩm đất.  
- Báo trạng thái bơm, độ ẩm, nhiệt độ qua Node-RED dashboard.  
- Buzzer cảnh báo khi hết nước.  
- Điều khiển từ xa bơm nước và cảnh báo qua MQTT.  
- Ghi log dữ liệu cảm biến (nhiệt độ, độ ẩm, soil moisture).

---

## 3. Phần cứng
- **Vi điều khiển:** ESP32  
- **Cảm biến:** DHT11, cảm biến độ ẩm đất, water sensor  
- **Actuator:** Relay 5V cho máy bơm chìm, buzzer, LCD hiển thị thông số trực tiếp  
- **Kết nối MQTT:**  
  - `iot/esp32/cmd/buzzer` → điều khiển buzzer  
  - `iot/esp32/cmd/pump` → điều khiển máy bơm  
  - `iot/esp32/state/pump` → trạng thái bơm  
  - `iot/esp32/data` → gửi dữ liệu cảm biến, ví dụ:  
    ```json
    {
      "temp": 26.2,
      "hum": 67.0,
      "soil_percent": 91,
      "soil_state": 0,
      "water": 103,
      "pump": 0
    }
    ```

---

## 4. Sơ đồ kết nối & hình ảnh
- **Sơ đồ mạch Fritzing:** `docs/images/fritzing_diagram.png`  
- **Ảnh hệ thống thực tế:** `docs/images/system_photo.jpg`  
- **Ảnh dashboard giao diện chính:** `docs/images/dashboard_home.png`  
- **Ảnh dashboard biểu đồ:** `docs/images/dashboard_chart.png`

## 5. Video demo
- **Video demo:** `docs/videos/demo.mp4`

## 6. Phần mềm & cài đặt
### 6.1 Firmware ESP32
- Mở PlatformIO.
- Cấu hình platformio.ini các chân cũng như thư viện cần thiết
- Cấu hình thông tin Wifi và MQTT broker:
```cpp
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASS "YOUR_WIFI_PASSWORD"
#define MQTT_BROKER "broker_address"
```
### 6.2 Node-RED
- Import NodeRED/flows.json vào Node-RED.
- Cài đặt node cần thiết nếu chưa có (ví dụ: node-red-dashboard, node-red-contrib-mqtt).
- Chỉnh sửa các topic MQTT nếu khác với firmware.
- Mở dashboard để giám sát và điều khiển.

## 7. Kết quả & quan sát
- Bơm tự động bật khi đất khô, tắt khi đủ nước.
- Buzzer cảnh báo khi water sensor phát hiện hết nước.
- Dashboard cập nhật dữ liệu theo thời gian thực.
- Log dữ liệu cho phép phân tích độ ẩm và nhiệt độ để tối ưu tưới.

## 8. Kết luận
- Hệ thống hoạt động khá ổn định, đáp ứng mục tiêu tiết kiệm nước và giám sát từ xa.
- Còn 1 vài chỗ cần tối ưu như khi bật nước thì màn hình lcd bị nhảy loạn, không ổn định
- Có thể nâng cấp bằng các tính năng: tự động dự đoán lịch tưới, điều khiển từ ứng dụng di động, lưu trữ dữ liệu trên server cloud.