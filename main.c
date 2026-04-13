//
// MAIN.C
//


#include <stdio.h>
#include <stdint.h>

#include "pico/stdlib.h"

#include "dac_pwm.h"
#include "func_gen.h"
#include "dbgmon.h"


#define DAC_GPIO   27


const int HIGHEST_FREQ = 20000;                // Set highest frequency PWM can produce

const int FREQ_GEN = 5000;                     // For testing 


int main(int, const char*)
{
   float value = 0.50;
   
   stdio_init_all();

   dac_init(DAC_GPIO, value, HIGHEST_FREQ);     // PWM square wave generator, GPIO 27, variable DC

   //HACK, later fg_init should probably initialize the DAC and not start it running until it's configured?
   fg_init(2*HIGHEST_FREQ, FREQ_GEN);  // Start function generator w/ Nyquist sampling rate

   dbm_init();                         // Start the serial debug monitor
   
   for (;;) {
      dbm_processChar();               // Debug monitory process
   }
   
   return 0;
}

