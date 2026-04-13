//
// FUNC_GEN.H
// Function generator
//

#pragma once

#include <stdbool.h>

#include "pico/stdlib.h"



typedef enum {
   WT_NONE,
   WT_SQUARE,
   WT_SAWTOOTH,
   WT_TRIANGLE,
   WT_SINE,
   WT_ARBITRARY,
} WAVEFORM_SHAPE;


void fg_init(int freq_sampling, int freq_wav);
bool fg_set_freq(int freq);
bool fg_set_shape(WAVEFORM_SHAPE shape);

