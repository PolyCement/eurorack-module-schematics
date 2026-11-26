#ifndef KEYS_H
#define KEYS_H

// number of keys
#define NUM_KEYS 12

// number of characters available for displaying key names (+1 for the end character)
#define KEY_NAME_LENGTH 3

// uh i guess i dont actually need an array of keys since i'm just using an int
// so just names is ok
const char key_c[KEY_NAME_LENGTH] PROGMEM = " C";
const char key_c_sharp[KEY_NAME_LENGTH] PROGMEM = "C#";
const char key_d[KEY_NAME_LENGTH] PROGMEM = " D";
const char key_d_sharp[KEY_NAME_LENGTH] PROGMEM = "D#";
const char key_e[KEY_NAME_LENGTH] PROGMEM = " E";
const char key_f[KEY_NAME_LENGTH] PROGMEM = " F";
const char key_f_sharp[KEY_NAME_LENGTH] PROGMEM = "F#";
const char key_g[KEY_NAME_LENGTH] PROGMEM = " G";
const char key_g_sharp[KEY_NAME_LENGTH] PROGMEM = "G#";
const char key_a[KEY_NAME_LENGTH] PROGMEM = " A";
const char key_a_sharp[KEY_NAME_LENGTH] PROGMEM = "A#";
const char key_b[KEY_NAME_LENGTH] PROGMEM = " B";

const char *const keys[NUM_KEYS] PROGMEM = {
  key_c,
  key_c_sharp,
  key_d,
  key_d_sharp,
  key_e,
  key_f,
  key_f_sharp,
  key_g,
  key_g_sharp,
  key_a,
  key_a_sharp,
  key_b
};

#endif
