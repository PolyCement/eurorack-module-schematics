#ifndef SCREEN_H
#define SCREEN_H

// TODO: do i actually need to include wire here,
#include <Arduino.h>
#include <Wire.h>
#include <U8x8lib.h>
#include "pawfont.h"
#include "scales.h"
#include "keys.h"

void initScreen();
void drawManifesto();

class ScreenRow {
  public:
    void init(
      const uint8_t row_idx, const uint8_t initial_scale, const uint8_t initial_key, const bool initial_mode
    );
    void setScale(const uint8_t new_scale);
    void setKey(const uint8_t new_key);
    void setMode(const bool new_mode);
    void update();

  private:
    uint8_t scale_, key_, y_pos_;
    bool is_scale_mode_, scale_dirty_, key_dirty_, mode_dirty_;
};

#endif
