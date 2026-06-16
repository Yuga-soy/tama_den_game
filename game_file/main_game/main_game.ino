#include <LovyanGFX.hpp>
#include "Character.h"
#include "YokaiCharacter.h"
#include "TouchSensor.h"
#include "Haptics.h"

// ==========================================
// ハードウェア・ピン定義
// ==========================================
// アナログ入力 (ADC) - 計3本
#define PIN_TOUCH_SENSOR 26 // ALPHA接触位置センサ
#define PIN_ACCEL_X      27 // 加速度センサ (X軸)
#define PIN_ACCEL_Y      28 // 加速度センサ (Y軸)

// デジタル入力 (タクトスイッチ) - 内部プルアップ使用
#define PIN_SW_1 2
#define PIN_SW_2 3
#define PIN_SW_3 4
#define PIN_SW_4 5

// 出力 (PWM / デジタル)
#define PIN_BUZZER 22       // 圧電サウンダ (Core1用BGM)
#define PIN_MOTOR  21       // ブラシレス振動モータ (要トランジスタ)
#define PIN_LED    20       // 外部LED

// ==========================================
// LovyanGFX カスタム設定 (Raspberry Pi Pico + ILI9341)
// ==========================================
class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ILI9341 _panel_instance;
  lgfx::Bus_SPI       _bus_instance;
public:
  LGFX(void) {
    { // SPIバスの設定
      auto cfg = _bus_instance.config();
      cfg.spi_host = 1;         // SPI1を使用
      cfg.spi_mode = 0;
      cfg.freq_write = 40000000;// 40MHz
      cfg.pin_sclk = 10;
      cfg.pin_mosi = 11;
      cfg.pin_miso = 12;
      cfg.pin_dc   = 15;
      _bus_instance.config(cfg);
      _panel_instance.setBus(&_bus_instance);
    }
    { // パネルの設定
      auto cfg = _panel_instance.config();
      cfg.pin_cs   = 13;
      cfg.pin_rst  = 14;
      cfg.panel_width  = 240;
      cfg.panel_height = 320;
      _panel_instance.config(cfg);
    }
    setPanel(&_panel_instance);
  }
};

LGFX tft;
Character tamako;

// ==========================================
// Core 0: メインセットアップ
// ==========================================
void setup() {
  Serial.begin(115200);

  // ピンの初期化
  pinMode(PIN_SW_1, INPUT_PULLUP);
  pinMode(PIN_SW_2, INPUT_PULLUP);
  pinMode(PIN_SW_3, INPUT_PULLUP);
  pinMode(PIN_SW_4, INPUT_PULLUP);
  pinMode(PIN_MOTOR, OUTPUT);
  pinMode(PIN_LED, OUTPUT);

  // 液晶の初期化
  tft.begin();
  tft.setRotation(1); // 横画面
  tft.fillScreen(TFT_BLACK);

  // 妖怪ちゃんの初期化
  tamako.init();
}

// ==========================================
// Core 0: メインループ
// ==========================================
void loop() {
  // 【Step 1用テストロジック】
  // 状態遷移のテストを行います。
  static unsigned long lastUpdate = 0;
  if (millis() - lastUpdate > 3000) {
    lastUpdate = millis();
    tamako.addAffection(15); // 15ずつ親愛度を加算
  }

  // 妖怪ちゃんの状態を描画
  tamako.draw(&tft);

  delay(50); // 処理負荷を下げるためのウェイト
}
