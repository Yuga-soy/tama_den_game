#ifndef HAPTICS_H
#define HAPTICS_H
#include <Arduino.h>

class Haptics {
  private:
    int _pin;
    unsigned long _stopTime;
    bool _isPlaying;
  public:
    Haptics(int pin);
    void init();
    // intensity: 0〜255 (PWMの強さ), duration: ミリ秒
    void play(int intensity, unsigned long duration);
    void update(); // 毎フレーム呼んで振動を止めるか監視する
};
#endif