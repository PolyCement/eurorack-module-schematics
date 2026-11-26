#include "rot_enc.h"

void RotEnc::init(const uint8_t pin_a_num, const uint8_t pin_b_num) {
  pin_a_num_ = pin_a_num;
  pin_b_num_ = pin_b_num;

  pinMode(pin_a_num_, INPUT);
  pinMode(pin_b_num_, INPUT);

  prev_rot_a_ = false;
}

rot_dir_t RotEnc::read() {
  bool rot_a = digitalRead(pin_a_num_);
  bool rot_b = digitalRead(pin_b_num_);
  rot_dir_t rotation = ROT_DIR_NONE;

  // if pin a just went low
  if (rot_a != prev_rot_a_ && !rot_a) {
    // b is high so we went counter clockwise
    if (rot_b) rotation = ROT_DIR_CCW;
    // b is low so we went clockwise
    else rotation = ROT_DIR_CW;
  }

  // remember what pin a was
  prev_rot_a_ = rot_a;

  return rotation;
}
