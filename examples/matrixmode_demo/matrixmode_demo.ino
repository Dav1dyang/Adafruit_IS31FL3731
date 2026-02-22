/*
 * Matrix Mode Demo for IS31FL3731
 *
 * Demonstrates using the Adafruit_IS31FL3731_Matrix class to address
 * a single matrix (Matrix A = 8x9, 72 LEDs) independently.
 *
 * Change IS31_MATRIX_A to IS31_MATRIX_B to use the other matrix,
 * or IS31_MATRIX_BOTH for the full 16x9 (144 LED) grid.
 */

#include <Adafruit_GFX.h>
#include <Adafruit_IS31FL3731.h>
#include <Wire.h>

// Select which matrix to use
Adafruit_IS31FL3731_Matrix ledmatrix =
    Adafruit_IS31FL3731_Matrix(IS31_MATRIX_A);

void setup() {
  Serial.begin(9600);
  Serial.println("IS31FL3731 Matrix Mode Demo");

  if (!ledmatrix.begin()) {
    Serial.println("IS31 not found");
    while (1)
      ;
  }
  Serial.println("IS31 found!");

  // --- Linear pixel addressing demo ---
  // Light each of the 72 pixels one at a time
  Serial.println("Linear sweep...");
  for (uint8_t i = 0; i < ledmatrix.getNumPixels(); i++) {
    ledmatrix.setPixel(i, 40);
    delay(30);
  }
  delay(500);

  // Clear by setting all pixels to 0
  for (uint8_t i = 0; i < ledmatrix.getNumPixels(); i++) {
    ledmatrix.setPixel(i, 0);
  }

  // --- GFX drawPixel demo ---
  // Draw a diagonal line across the 8x9 grid
  Serial.println("Diagonal line...");
  for (uint8_t x = 0; x < 8; x++) {
    ledmatrix.drawPixel(x, x, 60);
  }
  delay(1000);
}

// Brightness sweep table
uint8_t sweep[] = {1,  2,  3,  4,  6,  8,  10, 15, 20, 30, 40, 60,
                   60, 40, 30, 20, 15, 10, 8,  6,  4,  3,  2,  1};

void loop() {
  // Animated swirl on the 8x9 grid
  for (uint8_t incr = 0; incr < 24; incr++)
    for (uint8_t x = 0; x < 8; x++)
      for (uint8_t y = 0; y < 9; y++)
        ledmatrix.drawPixel(x, y, sweep[(x + y + incr) % 24]);
  delay(20);
}
