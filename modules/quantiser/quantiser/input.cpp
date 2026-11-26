#include "input.h"

void Input::init(const uint8_t pin_num) {
  pin_num_ = pin_num;

  // initialise readings, totals and averages
  const uint16_t initial_cv = analogRead(pin_num_) * 4;
  for (uint8_t thisReading = 0; thisReading < NUM_READINGS; thisReading++) {
    readings_[thisReading] = initial_cv;
  }
  total_ = initial_cv * NUM_READINGS;

  read_index_ = 0;
}

uint16_t Input::read() {
  // update total, advance index
  total_ -= readings_[read_index_];
  readings_[read_index_] = analogRead(pin_num_) * 4;
  total_ += readings_[read_index_];

  read_index_ = (read_index_ + 1) % NUM_READINGS;

  return total_ / NUM_READINGS;
}
