#include <Arduino.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>

// --- Wiring Pinout for DHT11 ---
// VCC: Connect to ESP32-C3 Mini 3.3V or 5V
// GND: Connect to ESP32-C3 Mini GND
// DATA: Connect to ESP32-C3 Mini GPIO 4
#define DHTPIN 4       
#define DHTTYPE DHT22  

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- DHT22 Sensor Test ---");
  dht.begin();
  Serial.println("DHT22 Initialized. Waiting for first reading...");
}

void loop() {
  // Reading temperature or humidity takes about 250 milliseconds!
  float h = dht.readHumidity();
  float t = dht.readTemperature(); // Read temperature as Celsius

  // Check if any reads failed and exit early (to try again).
  if (isnan(h) || isnan(t)) {
    Serial.println(F("Failed to read from DHT sensor!"));
  } else {
    Serial.print(F("Humidity: "));
    Serial.print(h);
    Serial.print(F("%  Temperature: "));
    Serial.print(t);
    Serial.println(F(" C"));
  }

  delay(2000); // DHT11 needs at least 2 seconds between readings
}
