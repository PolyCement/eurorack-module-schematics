// stuff for printing to the display
#include "screen.h"

// TODO: ...can this be a const?
U8X8_SSD1306_64X32_1F_HW_I2C u8x8(U8X8_PIN_NONE);

// i... really dont feel like messing with font conversions rn.....
// besides.... doing this manually is actually kind of fun?
const uint8_t arrowTiles[4][8] = {
  {0x30, 0x38, 0x1c, 0xfe, 0xfe, 0x1c, 0x38, 0x30},
  {0x00, 0x00, 0x00, 0x3f, 0x7f, 0x60, 0x60, 0x60},
  {0x00, 0x00, 0x00, 0xfc, 0xfe, 0x06, 0x06, 0x06},
  {0x0c, 0x1c, 0x38, 0x7f, 0x7f, 0x38, 0x1c, 0x0c}
};

const uint8_t leftArrow[2][8] = {
  {0x00, 0x80, 0xc0, 0xe0, 0xf0, 0xb0, 0x80, 0x80},
  {0x00, 0x01, 0x03, 0x07, 0x0f, 0x0d, 0x01, 0x01}
};
const uint8_t rightArrow[2][8] = {
  {0x00, 0x80, 0x80, 0xb0, 0xf0, 0xe0, 0xc0, 0x80},
  {0x00, 0x01, 0x01, 0x0d, 0x0f, 0x07, 0x03, 0x01}
};
const uint8_t noArrow[2][8] = {
  {0x00, 0x00, 0x80, 0xc0, 0xc0, 0x80, 0x00, 0x00},
  {0x00, 0x00, 0x01, 0x03, 0x03, 0x01, 0x00, 0x00}
};

// buffers for reading and printing scales
char scale_buffer[5];
char key_buffer[3];

// these two functions involve the screen as a whole, so they're not on the object
void initScreen() {
  u8x8.begin();

  // doktor! turn off my internal pull-up resistors!
  // TODO: uh do i still need this? i assume so since i'm still using wire??
  // TODO: copied this from the clock module, can't remember what the above todo means,
  digitalWrite(SDA, LOW);
  digitalWrite(SCL, LOW);
}

void drawManifesto() {
  u8x8.setFont(pawfont);
  u8x8.setCursor(0, 0);
  u8x8.print(F("KNUCKLE"));
  u8x8.setCursor(3, 2);
  u8x8.print(F("UP!!!"));
}

void ScreenRow::init(
  const uint8_t row_idx, const uint8_t initial_scale, const uint8_t initial_key, const bool initial_mode
) {
  y_pos_ = row_idx * 2;
  scale_ = initial_scale;
  key_ = initial_key;
  is_scale_mode_ = initial_mode;
  scale_dirty_ = key_dirty_ = mode_dirty_ = true;

  u8x8.clearLine(y_pos_);
  u8x8.clearLine(y_pos_ + 1);

  // not much point in doing a whole other function for this i guess? idk
  u8x8.drawTile(0, y_pos_, 1, arrowTiles[y_pos_]);
  u8x8.drawTile(0, y_pos_ + 1, 1, arrowTiles[y_pos_ + 1]);

  update();
}

void ScreenRow::setScale(const uint8_t new_scale) {
  if (new_scale == scale_) return;
  if (scale_has_key[new_scale] != scale_has_key[scale_]) key_dirty_ = mode_dirty_ = true;
  scale_ = new_scale;
  scale_dirty_ = true;
}

void ScreenRow::setKey(const uint8_t new_key) {
  if (new_key == key_) return;
  key_ = new_key;
  key_dirty_ = true;
}

void ScreenRow::setMode(const bool new_mode) {
  if (new_mode == is_scale_mode_) return;
  is_scale_mode_ = new_mode;
  mode_dirty_ = true;
}

void ScreenRow::update() {
  if (scale_dirty_) {
    u8x8.setCursor(1, y_pos_);
    strcpy_P(scale_buffer, (char *)pgm_read_word(&(scale_names[scale_])));
    u8x8.print(scale_buffer);

    scale_dirty_ = false;
  }

  if (key_dirty_) {
    u8x8.setCursor(6, y_pos_);
    if (scale_has_key[scale_]) {
      strcpy_P(key_buffer, (char *)pgm_read_word(&(keys[key_])));
      u8x8.print(key_buffer);
    } else {
      u8x8.print(F("--"));
    }

    key_dirty_ = false;
  }

  if (mode_dirty_) {
    if (!scale_has_key[scale_]) {
      u8x8.drawTile(5, y_pos_, 1, noArrow[0]);
      u8x8.drawTile(5, y_pos_ + 1, 1, noArrow[1]);
    } else if (is_scale_mode_) {
      u8x8.drawTile(5, y_pos_, 1, leftArrow[0]);
      u8x8.drawTile(5, y_pos_ + 1, 1, leftArrow[1]);
    } else {
      u8x8.drawTile(5, y_pos_, 1, rightArrow[0]);
      u8x8.drawTile(5, y_pos_ + 1, 1, rightArrow[1]);
    }

    mode_dirty_ = false;
  }
}
