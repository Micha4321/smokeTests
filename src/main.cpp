#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

void setup() {
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  // FreeFont setzen (kommt automatisch über TFT_eSPI.h + LOAD_GFXFF)
  tft.setFreeFont(&FreeSans12pt7b);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);

  // einfache Ausgabe
  tft.setCursor(20, 80);   // baseline!
  tft.print("FreeFont");

  tft.setCursor(20, 140);
  tft.print("Test 123");
}

void loop() {}