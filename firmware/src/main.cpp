#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_NeoMatrix.h>
#include <Adafruit_NeoPixel.h>

#define PIN        4
#define MWIDTH     32
#define MHEIGHT    16
#define BRIGHTNESS 50

Adafruit_NeoMatrix matrix = Adafruit_NeoMatrix(MWIDTH, MHEIGHT, PIN,
  NEO_MATRIX_TOP     + NEO_MATRIX_LEFT +
  NEO_MATRIX_COLUMNS + NEO_MATRIX_PROGRESSIVE,
  NEO_GRB            + NEO_KHZ800);

const uint16_t RED    = matrix.Color(255, 0, 0);
const uint16_t GREEN  = matrix.Color(0, 255, 0);
const uint16_t BLACK  = matrix.Color(0, 0, 0);

int playerOut = 0;
int playerIn  = 0;
bool showOut = true;

void drawNumber(int num, uint16_t color) {
  matrix.fillScreen(BLACK);
  matrix.setTextColor(color);
  matrix.setTextSize(2);
  matrix.setCursor(6, 2);
  if (num < 10) matrix.print("0");
  matrix.print(num);
  matrix.show();
}

void setup() {
  Serial.begin(115200);
  matrix.begin();
  matrix.setBrightness(BRIGHTNESS);
  drawNumber(0, RED);
}

void loop() {
  if (Serial.available()) {
    char cmd = Serial.read();
    if (cmd >= '0' && cmd <= '9') {
      if (showOut) {
        playerOut = playerOut * 10 + (cmd - '0');
        if (playerOut > 99) playerOut = 0;
        drawNumber(playerOut, RED);
      } else {
        playerIn = playerIn * 10 + (cmd - '0');
        if (playerIn > 99) playerIn = 0;
        drawNumber(playerIn, GREEN);
      }
    } else if (cmd == 's') {
      showOut = !showOut;
      drawNumber(showOut ? playerOut : playerIn, showOut ? RED : GREEN);
    } else if (cmd == 'c') {
      if (showOut) playerOut = 0;
      else playerIn = 0;
      drawNumber(0, showOut ? RED : GREEN);
    }
  }
}