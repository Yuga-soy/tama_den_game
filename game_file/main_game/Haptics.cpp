#include "Haptics.h"

Haptics::Haptics(int pin) {
  _pin = pin;
}

void Haptics::init() {
  pinMode(_pin, OUTPUT);
  analogWrite(_pin, 0);
  _isPlaying = false;
}

void Haptics::play(int intensity, unsigned long duration) {
  analogWrite(_pin, intensity); // トランジスタ経由でモータを駆動
  _stopTime = millis() + duration;
  _isPlaying = true;
}

void Haptics::update() {
  if (_isPlaying && millis() >= _stopTime) {
    analogWrite(_pin, 0); // 時間が来たら止める
    _isPlaying = false;
  }
}