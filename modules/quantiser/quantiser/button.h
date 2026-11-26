#ifndef BUTTON_H
#define BUTTON_H

#include <Arduino.h>

// TODO: maybe rewrite the clock's button code more like this,
class Button {
  public:
    void init(const uint8_t pin_num);
    bool read();

  private:
    uint8_t pin_num_;
    bool prev_state_;
};

#endif
