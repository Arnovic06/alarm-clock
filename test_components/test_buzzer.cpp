#include <Arduino.h>

// --- Wiring Pinout for Buzzer ---
// VCC (Positive): Connect to ESP32-C3 Mini GPIO 5
// GND (Negative): Connect to ESP32-C3 Mini GND
#define BUZZER_PIN 5   

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- Buzzer Tone Test ---");
}

void loop() {
  Serial.println("Beep: 1000Hz");
  tone(BUZZER_PIN, 1000, 500); // 1000Hz for 500ms
  delay(1000);

  Serial.println("Beep: 2000Hz");
  tone(BUZZER_PIN, 2000, 500); // 2000Hz for 500ms
  delay(1000);

  Serial.println("Beep: 3000Hz");
  tone(BUZZER_PIN, 3000, 500); // 3000Hz for 500ms
  delay(2000);
}
