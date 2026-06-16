#include "TouchSensor.h"

TouchSensor::TouchSensor(int pin) {
  _pin = pin;
}

void TouchSensor::init() {
  _lastVal = 0;
  _strokeCount = 0;
  _lastTouchTime = 0;
}

void TouchSensor::update() {
  int currentVal = analogRead(_pin);
  
  // 触っている（値がノイズの閾値より大きい）場合
  if (currentVal > 50) {
    // 前回との値の差分（指が移動した距離）を計算
    if (abs(currentVal - _lastVal) > 20) {
      _strokeCount++;
      _lastTouchTime = millis();
    }
    _lastVal = currentVal;
  }

  // 1秒以上触られなかったらストロークをリセット
  if (millis() - _lastTouchTime > 1000) {
    _strokeCount = 0;
  }
}

bool TouchSensor::isPetted() {
  // 一定距離以上指が動いたら「撫でられた」と判定
  if (_strokeCount > 15) {
    _strokeCount = 0; // 判定したらリセット
    return true;
  }
  return false;
}