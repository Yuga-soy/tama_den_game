#ifndef CHARACTER_H
#define CHARACTER_H

#include <LovyanGFX.hpp>

class Character {
  private:
    int _currentState; 
    int _affection;    

  public:
    Character();
    void init();
    void addAffection(int amount);
    void onTouched(int pressure); // ALPHAセンサ連動時に実装
    void draw(LGFX* tft);
};

#endif