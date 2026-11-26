#ifndef INPUT_H
#define INPUT_H

#include <Arduino.h>

// how many readings to average the input values across
#define NUM_READINGS 10

class Input {
  public:
    void init(const uint8_t pin_num);
    uint16_t read();

  private:
    uint8_t pin_num_, read_index_;
    uint16_t readings_[NUM_READINGS];
    uint16_t total_;
};

#endif
