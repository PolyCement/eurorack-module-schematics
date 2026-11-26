#include "quantiser.h"

// buffer for rotating the scale during key application
uint16_t rotation_buffer[MAX_SCALE_SIZE];

uint16_t Quantiser::init(const uint16_t raw_cv, const uint8_t initial_scale, const uint8_t initial_key) {
  // these need to have some kind of value i think?
  scale_ = key_ = 0;
  prev_cv_in_ = prev_cv_out_ = raw_cv;

  // now actually set the scale and key
  setScale(initial_scale);
  setKey(initial_key);

  // and return an initial quantised value
  return quantise(raw_cv);
}

uint16_t Quantiser::quantise(const uint16_t raw_cv) {
  // if scale is "NONE" just put out what we got in
  if (scale_ == 0) return raw_cv;

  if (scale_buffer_dirty_) {
    // if the scale buffer is marked dirty, load the current scale and key.
    // NOTE: this skips the input threshold check to force re-quantisation
    loadScaleAndKey();
    scale_buffer_dirty_ = false;
  } else {
    // if the raw cv input hasn't changed by more than half a note since we last did quantisation,
    // just return the output value from when that quantisation happened
    // NOTE: im doing this in here instead of during input handling so it isn't applied when scale is NONE
    // TODO: is that right to do tho, idk..
    int16_t diff = raw_cv - prev_cv_in_;
    if (diff < INPUT_VAL_CHANGE_THRESHOLD && diff > -INPUT_VAL_CHANGE_THRESHOLD) return prev_cv_out_;
  }

  // ok we can actually do quantisation now :O3
  // first check if the input is outside the scale's bounds (ie. below the lowest note or above the highest note)
  // if it is, return the scale's highest or lowest note as appropriate
  if (raw_cv < scale_buffer_[0]) return scale_buffer_[0];
  if (raw_cv > (calcScaleUpperBound() + (OCTAVE_SIZE * (NUM_OCTAVES - 1))))
    return scale_buffer_[scale_size_ - 1] + (OCTAVE_SIZE * (NUM_OCTAVES - 1));

  // ok if ur here it means unfortunately we have to actually think about this....
  // the scale buffer only contains the first octave of notes, so start by splitting off the "octave offset"
  uint16_t cv_in = raw_cv % OCTAVE_SIZE;
  uint16_t cv_out = raw_cv - cv_in;

  // next its time to account for the gap between octaves.
  // if its below the lower bound of the octave now, shift it up an octave (and knock 1 off cv_out to compensate)
  // NOTE: could probably just use a signed int here? this might save some extra checks in the main loop tho? idk
  if (cv_in < scale_buffer_[0]) {
    cv_in += OCTAVE_SIZE;
    cv_out -= OCTAVE_SIZE;
  }

  // now go through the scale's notes and find the closest match
  // NOTE: im using a while loop instead of a for cos i expect this to end early
  // (also cos "scale_size_" is actually 1 less than the number of items in the scale buffer, so it looked weird)
  uint8_t note_idx = 0;
  bool locked_in = false;
  while (!locked_in) {
    // go thru all the values til we find one that's bigger than the input value
    if (cv_in < scale_buffer_[note_idx]) {
      // set whichever value is closer as the output value
      if ((cv_in - scale_buffer_[note_idx - 1]) < (scale_buffer_[note_idx] - cv_in)) {
        cv_out += scale_buffer_[note_idx - 1];
      } else {
        cv_out += scale_buffer_[note_idx];
      }
      locked_in = true;
    }
    note_idx++;
  }

  // done! track the input and output values for next time, then return the new output value
  prev_cv_in_ = cv_in;
  prev_cv_out_ = cv_out;

  return cv_out;
}

void Quantiser::setScale(const uint8_t new_scale) {
  if (new_scale == scale_) return;
  scale_ = new_scale;
  scale_size_ = pgm_read_word(&(scale_sizes[new_scale]));
  scale_buffer_dirty_ = true;
}

void Quantiser::setKey(const uint8_t new_key) {
  if (new_key == key_) return;
  key_ = new_key;
  scale_buffer_dirty_ = true;
}

// function for loading the given scale and shifting it by the given number of semitones
// TODO: this still feels yucky somehow....
void Quantiser::loadScaleAndKey() {
  // don't do shit if the scale is 0 (none)
  if (scale_ == 0) return;

  // load up the given scale into the start of the scale buffer
  memcpy_P(scale_buffer_, pgm_read_word(&(scales[scale_])), scale_size_ * sizeof(uint16_t));

  // now shift it up by the given number of semitones
  // if the value goes outside the octave then wrap it, and note where it first happened
  if (DEBUG_ENABLED) Serial.println("rotation buffer:");
  uint8_t idx, wrap_point = 0;
  for (idx = 0; idx < scale_size_; idx++) {
    if (wrap_point <= 0 && scale_buffer_[idx] + (STORED_SEMITONE_SIZE * key_) >= STORED_OCTAVE_SIZE) {
      wrap_point = idx;
    }
    rotation_buffer[idx] = (scale_buffer_[idx] + (STORED_SEMITONE_SIZE * key_)) % STORED_OCTAVE_SIZE;
    if (DEBUG_ENABLED) Serial.println(rotation_buffer[idx]);
  }

  // now copy the values back in, using the wrap point to make sure they're still in the right order,
  // and keep going to fill out the rest of the values for all octaves of the scale
  if (DEBUG_ENABLED) Serial.println("result buffer:");
  for (idx = 0; idx < scale_size_; idx++) {
    scale_buffer_[idx] = round((float) rotation_buffer[((idx % scale_size_) + wrap_point) % scale_size_] / 4);
    if (DEBUG_ENABLED) Serial.println(scale_buffer_[idx]);
  }
  scale_buffer_[idx] = scale_buffer_[0] + OCTAVE_SIZE;
  if (DEBUG_ENABLED) Serial.println(scale_buffer_[idx]);
}

// return the highest note that doesn't go past the end of the octave
uint16_t Quantiser::calcScaleUpperBound() {
  return scale_buffer_[scale_size_] <= OCTAVE_SIZE ? scale_buffer_[scale_size_] : scale_buffer_[scale_size_ - 1];
}
