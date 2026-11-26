#ifndef ROT_ENC_H
#define ROT_ENC_H

#include <Arduino.h>

// all ways u can rotate that thaaaang
typedef enum rot_dir {
  ROT_DIR_CW,
  ROT_DIR_NONE,
  ROT_DIR_CCW
} rot_dir_t;

class RotEnc {
  public:
    void init(const uint8_t pin_a_num, const uint8_t pin_b_num);
    rot_dir_t read();

  private:
    uint8_t pin_a_num_, pin_b_num_;
    bool prev_rot_a_;
};

#endif
