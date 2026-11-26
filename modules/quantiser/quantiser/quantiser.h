#ifndef QUANTISER_H
#define QUANTISER_H

#include <Arduino.h>
#include "quantiser_config.h"
#include "scales.h"

// number of octaves. 5 of volts = 5 of octaves
#define NUM_OCTAVES 5

// "size" of an octave and a semitone given the 12-bit precision of the output dac
#define OCTAVE_SIZE 819

// same again but accounting for the values being stored multiplied by 4
// (a semitone is 68.25 "dac units" or whatever and i don't want to deal with floats....)
#define STORED_OCTAVE_SIZE 3276
#define STORED_SEMITONE_SIZE 273

// how much the input value needs to change by before quantisation triggers again
#define INPUT_VAL_CHANGE_THRESHOLD 4

// TODO: still not really convinced that an object is the best fit here... hmm
class Quantiser {
  public:
    uint16_t init(const uint16_t raw_cv, const uint8_t initial_scale, const uint8_t initial_key);
    void setScale(const uint8_t new_scale);
    void setKey(const uint8_t new_key);
    uint16_t quantise(const uint16_t raw_cv);

  private:
    bool scale_buffer_dirty_;
    uint8_t scale_, scale_size_, key_;
    uint16_t prev_cv_in_, prev_cv_out_;
    uint16_t scale_buffer_[MAX_SCALE_SIZE + 1];

    void loadScaleAndKey();
    uint16_t calcScaleUpperBound();
};

#endif
