#include <Adafruit_GFX.h>      // Core graphics library
#include <Adafruit_ST7789.h>   // Hardware-specific library for ST7789
#include <SPI.h>

// =======================
// TFT Configuration
// =======================
#define TFT_WIDTH  240
#define TFT_HEIGHT 240

#define TFT_CS     38
#define TFT_MOSI   39
#define TFT_SCLK   40
#define TFT_MISO   41
#define TFT_RST    37
#define TFT_DC     17
#define TFT_BL     18

#define TFT_RGB_ORDER TFT_RGB  // (Adafruit library ignores this — used only in TFT_eSPI)

// =======================
// Create SPI and Display
// =======================

// Create an SPI object manually (custom pins)
SPIClass spi = SPIClass(FSPI);  // or use FSPI if you prefer SPI2
Adafruit_ST7789 tft = Adafruit_ST7789(&spi, TFT_CS, TFT_DC, TFT_RST);

void setup() {
  Serial.begin(115200);
  Serial.println("Adafruit ST7789 Test with Custom SPI Pins");

  // Backlight pin setup
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);  // Turn on backlight

  // Initialize custom SPI bus
  spi.begin(TFT_SCLK, TFT_MISO, TFT_MOSI, TFT_CS);

  // Initialize display
  tft.init(TFT_WIDTH, TFT_HEIGHT);  // 240x240 display
  tft.setRotation(0);               // adjust if needed
  tft.fillScreen(ST77XX_BLACK);

  // Draw test graphics
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.println("Hello ESP32-S3!");

  tft.drawRect(20, 50, 100, 100, ST77XX_RED);
  tft.fillCircle(150, 120, 40, ST77XX_BLUE);
}

void loop() {
  // Animate something simple
  static uint16_t color = ST77XX_RED;
  tft.fillScreen(color);
  color = (color == ST77XX_RED) ? ST77XX_BLUE : ST77XX_RED;
  delay(1000);
}
