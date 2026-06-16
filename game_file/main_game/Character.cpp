#include "Character.h"

Character::Character() {
  _currentState = 0;
  _affection = 0;
}

void Character::init() {
  _currentState = 0;
  _affection = 0;
}

// 親愛度を加算し、閾値に合わせて状態を遷移させる関数
void Character::addAffection(int amount) {
  _affection += amount;
  
  if (_affection >= 100) {
    _affection = 100; // 100でカンスト
  }

  // === 感情ステートマシン ===
  if (_affection >= 80) {
    // 困難な処理を完了し、最適化された状態（デレ）
    _currentState = 2; 
  } else if (_affection >= 40) {
    // 予期せぬノイズ（スキンシップ）に対しての処理落ち（パニック）
    _currentState = 1; 
  } else {
    // 初期状態（警戒）
    _currentState = 0; 
  }
}

// 画面描画の処理（今回は画像を使わず、文字と色だけで表現）
void Character::draw(LGFX* tft) {
  tft->startWrite(); // LovyanGFXの高速描画開始まじない

  // 状態に応じて背景色と文字を切り替える
  if (_currentState == 0) {
    tft->fillScreen(TFT_DARKGREEN);
    tft->setTextColor(TFT_WHITE, TFT_DARKGREEN);
    tft->drawString("State: 0 (ALERT)", 10, 10, 4);
    tft->drawString("Who are you...?", 10, 40, 2);
  }
  else if (_currentState == 1) {
    tft->fillScreen(TFT_MAROON); // 警告色
    tft->setTextColor(TFT_YELLOW, TFT_MAROON);
    tft->drawString("State: 1 (PANIC / ><)", 10, 10, 4);
    tft->drawString("Processing Error...!!", 10, 40, 2);
  }
  else if (_currentState == 2) {
    tft->fillScreen(TFT_PINK);
    tft->setTextColor(TFT_BLACK, TFT_PINK);
    tft->drawString("State: 2 (DERE)", 10, 10, 4);
    tft->drawString("Task Optimal.", 10, 40, 2);
  }

  // 画面の下部に親愛度の数値をバーのように表示する
  tft->setCursor(10, 100);
  tft->setTextSize(2);
  tft->printf("Affection: %d / 100  ", _affection);

  tft->endWrite(); // 描画完了
}