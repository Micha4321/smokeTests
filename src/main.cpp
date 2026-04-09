#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

void setup() {
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);

  int y = 40;

  // --- Sans (Standard) ---
  tft.setFreeFont(&FreeSans12pt7b);
  tft.setCursor(10, y);
  tft.print("Sans 12pt");
  y += 40;

  // --- Serif ---
  tft.setFreeFont(&FreeSerif12pt7b);
  tft.setCursor(10, y);
  tft.print("Serif 12pt");
  y += 40;

  // --- Mono ---
  tft.setFreeFont(&FreeMono12pt7b);
  tft.setCursor(10, y);
  tft.print("Mono 12pt");
  y += 40;

  // --- Bold Sans ---
  tft.setFreeFont(&FreeSansBold12pt7b);
  tft.setCursor(10, y);
  tft.print("Sans Bold");
  y += 40;

  // --- Serif Bold ---
  tft.setFreeFont(&FreeSerifBold12pt7b);
  tft.setCursor(10, y);
  tft.print("Serif Bold");
  y += 40;

  // --- Zahlen / Mischung ---
  tft.setFreeFont(&FreeSans12pt7b);
  tft.setCursor(10, y);
  tft.print("1234 +-*/");
}

void loop() {}