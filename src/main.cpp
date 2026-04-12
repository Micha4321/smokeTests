#include <Arduino.h>
#include <TFT_eSPI.h>
#include "digits/digits.h"
#include <TJpg_Decoder.h>

TFT_eSPI tft = TFT_eSPI();

struct DigitGlyph {
  const uint8_t* data;
  uint32_t len;
};


bool tft_output(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t *bitmap)
{
  tft.pushImage(x, y, w, h, bitmap);
  return true;
}


const DigitGlyph digitMap[11] = {
  {digit_0, digit_0_len},
  {digit_1, digit_1_len},
  {digit_2, digit_2_len},
  {digit_3, digit_3_len},
  {digit_4, digit_4_len},
  {digit_5, digit_5_len},
  {digit_6, digit_6_len},
  {digit_7, digit_7_len},
  {digit_8, digit_8_len},
  {digit_9, digit_9_len},
  {digit_blank, digit_blank_len}
};


void runDigitSmoketest()
{
  const int digitW = 76;
  const int digitH = 106;
  const int gap = 15;

  const int screenW = tft.width();   // 320
  const int screenH = tft.height();  // 240

  // Gesamtbreite: 4 Digits + Gap
  const int totalW = 4 * digitW + gap;

  const int x0 = 2;
  const int y  = (screenH - digitH) / 2;

  // feste X-Positionen
  const int xPos[4] = {
    x0,
    x0 + digitW,
    x0 + 2*digitW + gap,
    x0 + 3 * digitW + gap
  };

  static uint8_t slot = 0;       // welcher Slot wird aktualisiert
  static uint8_t value = 1;      // Start bei 1 wie gewünscht
  static uint32_t last = 0;

  if (millis() - last < 3000) return;
  last = millis();

  // Mapping: 1..9, dann blank (=10), dann wieder 1
  uint8_t idx = (value <= 9) ? value : 10;

  const DigitGlyph& g = digitMap[idx];
  TJpgDec.drawJpg(xPos[slot], y, g.data, g.len);

  // nächster Wert
  value++;
  if (value > 10) value = 1;

  // nächster Slot
  slot++;
  if (slot > 3) slot = 0;
}


void setup()
{
  tft.begin();
  tft.setRotation(1);
  tft.setSwapBytes(true);

  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, TFT_BACKLIGHT_ON);

  TJpgDec.setCallback(tft_output);
  TJpgDec.setJpgScale(1);

  tft.fillScreen(TFT_DARKGREY);
}


void loop()
{
  runDigitSmoketest();
}