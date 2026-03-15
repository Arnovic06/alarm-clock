#include <Arduino.h>
#include <WiFi.h>
#include "time.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <Adafruit_NeoPixel.h>

// --- Configuration ---
const char* ssid     = "ESP32_TEST";
const char* password = "Arnav123";

const char* ntpServer1 = "time.google.com";
const char* ntpServer2 = "pool.ntp.org";

const long  gmtOffset_sec = 19800; // IST
const int   daylightOffset_sec = 0;

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET    -1
#define SCREEN_ADDRESS 0x3C

#define DHTPIN 4
#define DHTTYPE DHT22
#define RGB_PIN 6
#define BUZZER_PIN 5

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
DHT dht(DHTPIN, DHTTYPE);
Adafruit_NeoPixel pixels(1, RGB_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  Serial.begin(115200);
  delay(2000);

  // 1. Initial Hardware Setup
  pixels.begin();
  pixels.clear(); 
  pixels.show();

  Wire.begin(8, 9);
  display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS);
  
  // WiFi Connection Screen (Horizontal)
  display.clearDisplay();
  display.setRotation(0); 
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 10);
  display.print("Connecting to");
  display.setCursor(0, 20);
  display.print("Earth......");
  display.display();

  dht.begin();
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  WiFi.begin(ssid, password);
  int retry = 0;
  while (WiFi.status() != WL_CONNECTED && retry < 30) {
      delay(500);
      retry++;
  }

  display.clearDisplay();
  display.setRotation(1); // Back to Vertical Clock Mode
  display.display();

  if(WiFi.status() == WL_CONNECTED) {
    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer1, ntpServer2);
  }
}

void loop() {
  struct tm timeinfo;
  bool timeValid = getLocalTime(&timeinfo);

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // --- Vertical Layout ---
  // L1: HH
  display.setTextSize(2);
  display.setCursor(4, 5);
  if(timeValid) {
    int hour12 = timeinfo.tm_hour % 12;
    if (hour12 == 0) hour12 = 12;
    display.printf("%02d", hour12);
  } else {
    display.print("??");
  }

  // L2: MM
  display.setCursor(4, 30);
  if(timeValid) {
    display.printf("%02d", timeinfo.tm_min);
  } else {
    display.print("??");
  }

  // L3: AM/PM + SS Split
  display.setTextSize(1);
  if(timeValid) {
    const char* ampmStr = (timeinfo.tm_hour < 12) ? "AM" : "PM";
    int s1 = timeinfo.tm_sec / 10;
    int s2 = timeinfo.tm_sec % 10;

    display.setCursor(2, 52);
    display.print(ampmStr);
    display.printf(" %d", s1);
    
    display.setCursor(20, 62); 
    display.printf("%d", s2);
  } else {
    display.setCursor(4, 52);
    display.print("-- --");
  }

  // DHT Data
  display.setCursor(2, 80);
  if(!isnan(t)) {
    display.printf("%dC", (int)t);
  } else {
    display.print("ERR C");
  }

  display.setCursor(2, 100);
  if(!isnan(h)) {
    display.printf("%d%%", (int)h);
  } else {
    display.print("ERR %");
  }

  display.display();

  // --- Alert Logic: NeoPixel & Buzzer ---
  static int brightness = 50;
  static int delta = 3; // Reduced from 8 for slower breathing
  brightness += delta;
  if(brightness >= 220 || brightness <= 40) delta = -delta;

  if (isnan(t) || isnan(h)) {
    // Sensor Error: Pulsing Calibrated Yellow, No sound
    pixels.setPixelColor(0, pixels.Color(brightness * 0.3, brightness, 0));
    analogWrite(BUZZER_PIN, 0);
  } else if (t > 32) {
    // Red Stage (High Temp): Pulsing Red + Louder Beep at peak
    pixels.setPixelColor(0, pixels.Color(brightness, 0, 0));
    if (brightness >= 210) analogWrite(BUZZER_PIN, 40); 
    else analogWrite(BUZZER_PIN, 0);
  } else if (h > 60) {
    // Yellow Stage (High Hum): Pulsing Calibrated Yellow + Soft Beep at peak
    pixels.setPixelColor(0, pixels.Color(brightness * 0.3, brightness, 0));
    if (brightness >= 210) analogWrite(BUZZER_PIN, 5);
    else analogWrite(BUZZER_PIN, 0);
  } else {
    // Green Stage (OK): Pulsing Green, SILENT
    pixels.setPixelColor(0, pixels.Color(0, brightness, 0));
    analogWrite(BUZZER_PIN, 0);
  }
  pixels.show();

  delay(50); // High frequency loop for smooth breathing
}
