#include "button.h"

void Button::init(const uint8_t pin_num) {
  pin_num_ = pin_num;

  pinMode(pin_num_, INPUT);

  prev_state_ = false;
}

bool Button::read() {
  bool state = digitalRead(pin_num_);
  bool clicked = state != prev_state_ && !state;

  // remember what we seen
  prev_state_ = state;

  return clicked;
}
