#include <Arduino.h>
#include <Adafruit_MCP4728.h>
#include "quantiser_config.h"
#include "screen.h"
#include "rot_enc.h"
#include "button.h"
#include "quantiser.h"
#include "input.h"

// the number of "channels", or, "how many (mostly) separate quantisers are there?"
#define NUM_CHANNELS 2

// if u wired it wrong like i did, this should make correcting the code easier,
// (don't worry, i put them back the right way round here!)
#define QUANTIZER_1_CHANNEL MCP4728_CHANNEL_C
#define QUANTIZER_2_CHANNEL MCP4728_CHANNEL_D

// define like. everything?
Adafruit_MCP4728 dac;
RotEnc rotary_encoders[NUM_CHANNELS];
Button buttons[NUM_CHANNELS];
Quantiser quantisers[NUM_CHANNELS];
Input inputs[NUM_CHANNELS];
ScreenRow screenRows[NUM_CHANNELS];

// quantiser state
uint8_t current_scale[NUM_CHANNELS];
uint8_t current_key[NUM_CHANNELS];
// just using a bool for this for now since theres only 2 modes. if we're not in scale we're in key...
bool is_scale_mode[NUM_CHANNELS];

// for making sure i only update the dac if necessary.
// TODO: might be redundant...? check if the adafruit library already does this,
uint16_t prev_cv_out[NUM_CHANNELS];

void setup() {
  if (DEBUG_ENABLED) Serial.begin(9600);

  // if the address is wrong.... break on purpose! haha :O3
  if (!dac.begin(0x60)) while(1);

  // screen..?
  initScreen();

  // set up rotary encoders
  rotary_encoders[0].init( 7,  6);
  rotary_encoders[1].init(10, 11);

  // and their buttons,
  buttons[0].init( 8);
  buttons[1].init(12);

  // and the inputs
  inputs[0].init(A0);
  inputs[1].init(A1);

  // initialise internal state
  uint8_t channel_idx;
  for (channel_idx = 0; channel_idx < NUM_CHANNELS; channel_idx++) {
    // internal state
    current_scale[channel_idx] = 0;
    current_key[channel_idx] = 0;
    is_scale_mode[channel_idx] = true;
  }

  // set up quantisers and dac
  for (channel_idx = 0; channel_idx < NUM_CHANNELS; channel_idx++) {
    dac.setChannelValue(
      channel_idx == 0 ? QUANTIZER_1_CHANNEL : QUANTIZER_2_CHANNEL,
      quantisers[channel_idx].init(
        inputs[channel_idx].read(), current_scale[channel_idx], current_key[channel_idx]
      )
    );
  }

  // make the user look at my stupid joke for a couple seconds
  drawManifesto();

  delay(2000);

  // finally, initialise the ui
  for (channel_idx = 0; channel_idx < NUM_CHANNELS; channel_idx++) {
    screenRows[channel_idx].init(
      channel_idx, current_scale[channel_idx], current_key[channel_idx], is_scale_mode[channel_idx]
    );
  }
}

void loop() {
  for (int channel_idx = 0; channel_idx < NUM_CHANNELS; channel_idx++) {
    // respond to rotary encoder input
    switch (rotary_encoders[channel_idx].read()) {
      case ROT_DIR_CW:
        onClockwiseRotation(channel_idx);
        break;
      case ROT_DIR_CCW:
        onCounterClockwiseRotation(channel_idx);
        break;
    }

    // and clicks
    if (buttons[channel_idx].read()) onClick(channel_idx);

    // now update the ui.....
    screenRows[channel_idx].setScale(current_scale[channel_idx]);
    screenRows[channel_idx].setKey(current_key[channel_idx]);
    screenRows[channel_idx].setMode(is_scale_mode[channel_idx]);
    screenRows[channel_idx].update();

    // and the quantiser.........
    quantisers[channel_idx].setKey(current_key[channel_idx]);
    quantisers[channel_idx].setScale(current_scale[channel_idx]);

    // ....and finally do some actual quantisation. maybe.
    const uint16_t cv_out = quantisers[channel_idx].quantise(inputs[channel_idx].read());

    if (cv_out != prev_cv_out[channel_idx]) {
      if (DEBUG_ENABLED) Serial.println(cv_out);
      dac.setChannelValue(channel_idx == 0 ? QUANTIZER_1_CHANNEL : QUANTIZER_2_CHANNEL, cv_out);
      prev_cv_out[channel_idx] = cv_out;
    }
  }
}

// helpers for increasing or decreasing the scale or key
void onClockwiseRotation(const uint8_t channel_idx) {
  if (is_scale_mode[channel_idx]) {
    current_scale[channel_idx] = cycleUp(current_scale[channel_idx], NUM_SCALES);
  } else {
    current_key[channel_idx] = cycleUp(current_key[channel_idx], NUM_KEYS);
  }
}

void onCounterClockwiseRotation(const uint8_t channel_idx) {
  if (is_scale_mode[channel_idx]) {
    current_scale[channel_idx] = cycleDown(current_scale[channel_idx], NUM_SCALES);
  } else {
    current_key[channel_idx] = cycleDown(current_key[channel_idx], NUM_KEYS);
  }
}

// helpers for cycling through values. maybe theres a builtin that does this? idk
uint8_t cycleUp(const uint8_t val, const uint8_t max_val) {
  return (val + 1) % max_val;
}

uint8_t cycleDown(const uint8_t val, const uint8_t max_val) {
  return val == 0 ? max_val - 1 : val - 1;
}

// toggle mode, unless the current scale doesnt support keys, in which case just lock into scale mode
void onClick(const uint8_t channel_idx) {
  is_scale_mode[channel_idx] = !scale_has_key[current_scale[channel_idx]] || !is_scale_mode[channel_idx];
}
