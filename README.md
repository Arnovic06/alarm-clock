# Personal Alarm Clock (ESP32-C3)

A smart personal alarm system built with an ESP32-C3 Mini, featuring real-time environmental monitoring, NTP time synchronization, and a tiered alert system.

## 🚀 Features
- **NTP Time Synchronization**: Automatically fetches accurate time via WiFi (IST GMT+5:30).
- **Vertical OLED Interface**: 128x32 OLED rotated vertically for high readability.
- **Environmental Monitoring**: Integrated DHT22 sensor for temperature and humidity.
- **Tiered Alert Stages**:
  - 🟢 **Green (Healthy)**: Cool and dry. Silent operation.
  - 🟡 **Yellow (Warning)**: Humidity > 60%. Soft chirp and yellow NeoPixel pulse.
  - 🔴 **Red (Alert)**: Temperature > 32°C. Urgent beep and red NeoPixel pulse.
- **Custom UI**: "Connecting to Earth......" boot animation.
- **Hardware Calibration**: Custom NeoPixel mapping for accurate color representation.

## 🛠️ Hardware Stack
- ESP32-C3 Mini
- SSD1306 128x32 OLED
- DHT22 Sensor
- WS2812B NeoPixel
- Active/Passive Buzzer

## 💻 Development
Developed using **PlatformIO** on VS Code.
