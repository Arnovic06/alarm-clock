#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define RGB_PIN 6
#define NUMPIXELS 1

// We will try different configurations to see which one works
// Most 5050 NeoPixels are NEO_GRB, but some older ones are NEO_RGB
Adafruit_NeoPixel pixels(NUMPIXELS, RGB_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n--- NeoPixel DIAGNOSTIC TEST ---");
  Serial.println("Goal: Test if Blue/White fail due to Low Voltage or Code Order.");

  pixels.begin();
  pixels.setBrightness(255); // MAX BRIGHTNESS - helps "strike" the Blue LED if voltage is borderline
  pixels.show();
}

void loop() {
  // --- TEST 1: Pure Blue at Max Power ---
  Serial.println("Testing PURE BLUE (Max Brightness)");
  pixels.setPixelColor(0, pixels.Color(0, 0, 255)); 
  pixels.show();
  delay(3000);

  // --- TEST 2: Pure White (All channels) ---
  Serial.println("Testing PURE WHITE");
  pixels.setPixelColor(0, pixels.Color(255, 255, 255)); 
  pixels.show();
  delay(3000);

  // --- TEST 3: Pure Red ---
  Serial.println("Testing PURE RED");
  pixels.setPixelColor(0, pixels.Color(255, 0, 0)); 
  pixels.show();
  delay(3000);

  // --- TEST 4: Pure Green ---
  Serial.println("Testing PURE GREEN");
  pixels.setPixelColor(0, pixels.Color(0, 255, 0)); 
  pixels.show();
  delay(3000);

  Serial.println("Cycle complete. If Blue/White are still off, check your VCC pin!");
  Serial.println("Note: Blue needs ~3.3V. If your 3.3V pin is sagging to 3.0V, Blue will not light up.");
}
