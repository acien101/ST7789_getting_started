#include <Arduino.h>
#include "screen_setup.h"
#include <TFT_eSPI.h>

TFT_eSPI tft;  // reads pins & settings from screen_setup.h

void setup() {
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);   // turn on backlight

  Serial.begin(115200);

  Serial.println("Hola?");

  tft.init();                   // uses ST7789 + your pins
  tft.setRotation(0);
  delay(700);
  tft.fillScreen(TFT_BLACK);
  delay(700);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  delay(700);
  tft.setTextSize(2);
  delay(700);
  tft.setCursor(10, 10);
  delay(700);
  tft.println("TFT_eSPI on ESP32-S3");
  delay(700);
  tft.drawRect(20, 50, 120, 120, TFT_RED);
  delay(700);
  tft.fillCircle(160, 130, 40, TFT_BLUE);
  delay(700);
}

void loop() {
  static bool flip;
  tft.fillScreen(flip ? TFT_DARKGREEN : TFT_NAVY);
  flip = !flip;
  delay(700);
}
