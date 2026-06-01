#include "SPI.h"
#include "Adafruit_GFX.h"
#include "Adafruit_ILI9341.h"
#include "hiro_image.h"

#define TFT_DC 15
#define TFT_CS 13
#define TFT_MOSI 11
#define TFT_CLK 10
#define TFT_MISO 12
#define TFT_RST 14

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_MOSI, TFT_CLK, TFT_RST, TFT_MISO);

/*
// --- 構造体の定義 ---
struct Ball {
  int x, y;        // 座標
  int dx, dy;      // 速度
  int r;           // 半径
  uint16_t color;  // 色
};

// 構造体の実体（インスタンス）を作成して初期化
Ball myBall = {50, 50, 3, 2, 10, ILI9341_CYAN};

void setup() {
  Serial.begin(115200);
  tft.begin();
  tft.setRotation(1); 
  tft.fillScreen(ILI9341_BLACK); 
}

void loop() {
  // 1. 消去
  tft.fillCircle(myBall.x, myBall.y, myBall.r, ILI9341_BLACK);

  // 2. 更新
  myBall.x += myBall.dx;
  myBall.y += myBall.dy;

  // 3. 反射判定
  if (myBall.x - myBall.r <= 0 || myBall.x + myBall.r >= tft.width()) {
    myBall.dx = -myBall.dx; 
  }
  if (myBall.y - myBall.r <= 0 || myBall.y + myBall.r >= tft.height()) {
    myBall.dy = -myBall.dy; 
  }

  // 4. 描画
  tft.fillCircle(myBall.x, myBall.y, myBall.r, myBall.color);

  delay(16);
}
*/

//Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_MOSI, TFT_CLK, TFT_RST, TFT_MISO);

void setup() {
  Serial.begin(115200);
  tft.begin();
  tft.setRotation(1);
  tft.fillScreen(ILI9341_BLACK); // 背景を黒に
}

void loop() {
  // ★画面の(x=50, y=50)の位置に、幅128、高さ128でフルカラー描画！
  // (幅と高さの数字は、画像を作った時のサイズに合わせてください)
  tft.drawRGBBitmap(32, 0, img, 256, 256); 
  
  delay(100);
}