#ifndef SCALES_H
#define SCALES_H

// ok im gonna probably be messing with the sizes of these scale defs a lot so
#define CALC_SCALE_SIZE(scale) (sizeof(scale) / sizeof(scale[0]))

// number of scales
#define NUM_SCALES 20

// max number of notes in a scale
#define MAX_SCALE_SIZE 15

// number of characters available for displaying scale names (+1 for the end character i guess)
#define SCALE_NAME_LENGTH 5

// turns out using the values directly actually kind of sucks. so here's this.
#define NOTE_C 0
#define NOTE_D_FLAT 273
#define NOTE_D 546
#define NOTE_E_FLAT 819
#define NOTE_E 1092
#define NOTE_F 1365
#define NOTE_G_FLAT 1638
#define NOTE_G 1911
#define NOTE_A_FLAT 2184
#define NOTE_A 2457
#define NOTE_B_FLAT 2730
#define NOTE_B 3003

// i could do this with 1 big table defining output levels for 5 octaves like tinyquan does,
// but i want some weird microtonal stuff (eg. wendy carlos scales, wolf tuning) so i'm defining
// the output levels directly for each scale instead. in c (the key not the language) i guess.
// NOTE: with a 12-bit dac outputting v/oct between 0, and 5v, a semitone is 68.25 "dac units".
// to avoid rounding errors while shifting key, (and to avoid dealing with floats,) all values are
// multiplied by 4 here, then divided by 4 again after the key has been applied.

// dummy for "NONE". this one has special handling since it's basically a bypass
const uint16_t notes_none[0] PROGMEM = {};

// major
const uint16_t notes_major[7] PROGMEM = {
  NOTE_C, NOTE_D, NOTE_E, NOTE_F, NOTE_G, NOTE_A, NOTE_B
};

// minor
const uint16_t notes_minor[7] PROGMEM = {
  NOTE_C, NOTE_D, NOTE_E_FLAT, NOTE_F, NOTE_G, NOTE_A_FLAT, NOTE_B_FLAT
};

// harmonic minor
const uint16_t notes_harmonic_minor[7] PROGMEM = {
  NOTE_C, NOTE_D, NOTE_E_FLAT, NOTE_F, NOTE_G, NOTE_A_FLAT, NOTE_B
};

// chromatic
const uint16_t notes_chromatic[12] PROGMEM = {
  NOTE_C, NOTE_D_FLAT, NOTE_D, NOTE_E_FLAT, NOTE_E, NOTE_F,
  NOTE_G_FLAT, NOTE_G, NOTE_A_FLAT, NOTE_A, NOTE_B_FLAT, NOTE_B
};

// lydian
const uint16_t notes_lydian[7] PROGMEM = {
  NOTE_C, NOTE_D, NOTE_E, NOTE_G_FLAT, NOTE_G, NOTE_A, NOTE_B
};

// dorian
const uint16_t notes_dorian[7] PROGMEM = {
  NOTE_C, NOTE_D, NOTE_E_FLAT, NOTE_F, NOTE_G, NOTE_A, NOTE_B_FLAT
};

// major blues
const uint16_t notes_major_blues[6] PROGMEM = {
  NOTE_C, NOTE_D, NOTE_E_FLAT, NOTE_E, NOTE_G, NOTE_A
};

// minor blues
const uint16_t notes_minor_blues[6] PROGMEM = {
  NOTE_C, NOTE_E_FLAT, NOTE_F, NOTE_G_FLAT, NOTE_G, NOTE_B_FLAT
};

// major pentatonic
const uint16_t notes_major_pentatonic[5] PROGMEM = {
  NOTE_C, NOTE_D, NOTE_E, NOTE_G, NOTE_A
};

// minor pentatonic
const uint16_t notes_minor_pentatonic[5] PROGMEM = {
  NOTE_C, NOTE_E_FLAT, NOTE_F, NOTE_G, NOTE_B_FLAT
};

// major hexatonic
const uint16_t notes_major_hexatonic[6] PROGMEM = {
  NOTE_C, NOTE_D, NOTE_E, NOTE_F, NOTE_G, NOTE_A
};

// minor hexatonic
const uint16_t notes_minor_hexatonic[6] PROGMEM = {
  NOTE_C, NOTE_D, NOTE_E_FLAT, NOTE_F, NOTE_G, NOTE_B_FLAT
};

// monotonic, or, "round to the nearest octave"
const uint16_t notes_monotonic[1] PROGMEM = {
  NOTE_C
};

// vietnamese ditonic
const uint16_t notes_ditonic[2] PROGMEM = {
  NOTE_C, NOTE_D
};

// vietnamese tritonic
const uint16_t notes_tritonic[3] PROGMEM = {
  NOTE_C, NOTE_E_FLAT, NOTE_F
};

// vietnamese tetratonic
const uint16_t notes_tetratonic[4] PROGMEM = {
  NOTE_C, NOTE_E_FLAT, NOTE_F, NOTE_G
};

// now we're into the weird ones. can't use the defs here... but thats kind of the point, right?
// TODO: honestly i might wanna add a third mode at some point for switching tuning....
// problem is with a 12-bit dac most "normal" tunings would be indistinguishable from each other i think...?
// so....... maybe not worth.

// 15 equal divisions of the octave
const uint16_t notes_15edo[15] PROGMEM = {
     0,  218,  437,  655,  874, 1092, 1310, 1529, 1747, 1966, 2184, 2402, 2621, 2839, 3058
};

// wendy carlos' harmonic scale
const uint16_t notes_carlos_harmonic[12] PROGMEM = {
     0,  287,  557,  812, 1055, 1285, 1505, 1916, 2295, 2473, 2645, 2971
};

// chromatic, but in wolf tuning.
const uint16_t notes_wolf[12] PROGMEM = {
     0,  291,  429,  719,  857, 1286, 1714, 1852, 2143, 2281, 2571, 2709
};

const uint16_t *const scales[NUM_SCALES] PROGMEM = {
  notes_none,
  notes_major,
  notes_minor,
  notes_harmonic_minor,
  notes_chromatic,
  notes_lydian,
  notes_dorian,
  notes_major_blues,
  notes_minor_blues,
  notes_major_pentatonic,
  notes_minor_pentatonic,
  notes_major_hexatonic,
  notes_minor_hexatonic,
  notes_monotonic,
  notes_ditonic,
  notes_tritonic,
  notes_tetratonic,
  notes_15edo,
  notes_carlos_harmonic,
  notes_wolf
};

// the number of notes in each scale,
const uint8_t scale_sizes[] PROGMEM = {
  CALC_SCALE_SIZE(notes_none),
  CALC_SCALE_SIZE(notes_major),
  CALC_SCALE_SIZE(notes_minor),
  CALC_SCALE_SIZE(notes_harmonic_minor),
  CALC_SCALE_SIZE(notes_chromatic),
  CALC_SCALE_SIZE(notes_lydian),
  CALC_SCALE_SIZE(notes_dorian),
  CALC_SCALE_SIZE(notes_major_blues),
  CALC_SCALE_SIZE(notes_minor_blues),
  CALC_SCALE_SIZE(notes_major_pentatonic),
  CALC_SCALE_SIZE(notes_minor_pentatonic),
  CALC_SCALE_SIZE(notes_major_hexatonic),
  CALC_SCALE_SIZE(notes_minor_hexatonic),
  CALC_SCALE_SIZE(notes_monotonic),
  CALC_SCALE_SIZE(notes_ditonic),
  CALC_SCALE_SIZE(notes_tritonic),
  CALC_SCALE_SIZE(notes_tetratonic),
  CALC_SCALE_SIZE(notes_15edo),
  CALC_SCALE_SIZE(notes_carlos_harmonic),
  CALC_SCALE_SIZE(notes_wolf)
};

// whether or not each scale supports key shifting
const bool scale_has_key[NUM_SCALES] = { 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0 };

// scale names, squished down to fit 4 characters. hopefully theyre at least sort of comprehensible?
const char scale_name_none[SCALE_NAME_LENGTH] PROGMEM = "NONE";
const char scale_name_major[SCALE_NAME_LENGTH] PROGMEM = "MAJR";
const char scale_name_minor[SCALE_NAME_LENGTH] PROGMEM = "MINR";
const char scale_name_harmonic_minor[SCALE_NAME_LENGTH] PROGMEM = "HMIN";
const char scale_name_chromatic[SCALE_NAME_LENGTH] PROGMEM = "CHRM";
const char scale_name_lydian[SCALE_NAME_LENGTH] PROGMEM = "LYDN";
const char scale_name_dorian[SCALE_NAME_LENGTH] PROGMEM = "DORN";
const char scale_name_major_blues[SCALE_NAME_LENGTH] PROGMEM = "MAJB";
const char scale_name_minor_blues[SCALE_NAME_LENGTH] PROGMEM = "MINB";
const char scale_name_major_pentatonic[SCALE_NAME_LENGTH] PROGMEM = "MAJ5";
const char scale_name_minor_pentatonic[SCALE_NAME_LENGTH] PROGMEM = "MIN5";
const char scale_name_major_hexatonic[SCALE_NAME_LENGTH] PROGMEM = "MAJ6";
const char scale_name_minor_hexatonic[SCALE_NAME_LENGTH] PROGMEM = "MIN6";
const char scale_name_monotonic[SCALE_NAME_LENGTH] PROGMEM = "1TON";
const char scale_name_ditonic[SCALE_NAME_LENGTH] PROGMEM = "2TON";
const char scale_name_tritonic[SCALE_NAME_LENGTH] PROGMEM = "3TON";
const char scale_name_tetratonic[SCALE_NAME_LENGTH] PROGMEM = "4TON";
const char scale_name_15edo[SCALE_NAME_LENGTH] PROGMEM = "15ET";
const char scale_name_carlos_harmonic[SCALE_NAME_LENGTH] PROGMEM = "WCHR";
const char scale_name_wolf[SCALE_NAME_LENGTH] PROGMEM = "WOLF";

const char *const scale_names[NUM_SCALES] PROGMEM = {
  scale_name_none,
  scale_name_major,
  scale_name_minor,
  scale_name_harmonic_minor,
  scale_name_chromatic,
  scale_name_lydian,
  scale_name_dorian,
  scale_name_major_blues,
  scale_name_minor_blues,
  scale_name_major_pentatonic,
  scale_name_minor_pentatonic,
  scale_name_major_hexatonic,
  scale_name_minor_hexatonic,
  scale_name_monotonic,
  scale_name_ditonic,
  scale_name_tritonic,
  scale_name_tetratonic,
  scale_name_15edo,
  scale_name_carlos_harmonic,
  scale_name_wolf
};

#endif
