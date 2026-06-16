#ifndef TOUCH_SENSOR_H
#define TOUCH_SENSOR_H
#include <Arduino.h>

class TouchSensor {
  private:
    int _pin;
    int _lastVal;
    int _strokeCount;
    unsigned long _lastTouchTime;

  public:
    TouchSensor(int pin);
    void init();
    void update();
    bool isPetted(); // 撫でられたかどうかのフラグを返す
};
#endif