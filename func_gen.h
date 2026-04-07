//
// FUNC_GEN.H
// Function generator
//

#pragma once

#include "pico/stdlib.h"

bool fg_init(int freq_sampling, int freq_gen);
void fg_set_freq(int freq);

