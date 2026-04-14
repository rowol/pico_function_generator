//
// DAC_PWM.H
//

#pragma once

#include <stdbool.h>

bool dac_init(uint gpio, float level, int freq_max);
void dac_set(float level);
