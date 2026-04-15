//
// FUNC_GEN.C
// Function generator using dac module
//

#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#include "pico/stdlib.h"

#include "func_gen.h"
#include "dac_pwm.h"



#ifndef DAC_GPIO
 #define DAC_GPIO   27
#endif

const float PI = 3.1415927f;



//Singleton object
static struct 
{
   int freq_sampling;
   int freq;
   int freq_next;
   
   int cycle_ct;
   int cycle_max;

   int shape;         //Waveform shape
   int shape_next;
} m;

    


// Get the current sample, based on the waveform shape
// (Square/sawtooth/triangle start at lowest value, not zero crossing)
static float get_sample(void)
{
   float phase = (float)m.cycle_ct/m.cycle_max;   //Normalized phase

   switch (m.shape) {
      case WT_SQUARE:
         return m.cycle_ct > m.cycle_max/2 ? 0.0 : 1.0;

      case WT_SAWTOOTH:
         return phase;

      case WT_TRIANGLE:
         if (phase < 0.5)
            return phase*2;
         else
            return (1.0 - phase)*2;

      // sinf is faster than sin, but probably still not the best function to call in an interrupt/timer callback
      // context.  (Using sin was causing the Pico to hang when set to WT_SINE)   It would probably be a better
      // idea to maybe populate a sine table up front (?), use foreground processing, etc ... ?
      case WT_SINE:
         return (sinf(m.cycle_ct*2.0*PI/m.cycle_max) + 1.0) / 2.0;

      case WT_ARBITRARY:
         printf("ERR: Arbitrary waveform not yet supported\r\n");
         assert(false);
         return -1;

      default:
         printf("ERR: Unknown waveform shape\r\n");
         assert(false);
         return -1;
   }
}



//Timer callbacks are called in an interrupt context
static bool periodic_timer_callback(__unused struct repeating_timer *t)
{
   dac_set(get_sample());

   if (++m.cycle_ct > m.cycle_max) {
      m.cycle_ct = 0;

      //If there was a request to change frequency, do it now
      if (m.freq_next > 0) {
         m.freq  = m.freq_next;
         m.cycle_max = m.freq_sampling/m.freq - 1;
         m.freq_next = 0;
      }

      //If there was a request to change the shape, do it now
      if (m.shape_next != WT_NONE) {
         m.shape = m.shape_next;
         m.shape_next = WT_NONE;
      }
   }

   return true;         //Keep repeating 
}



void fg_init(int freq_max, int freq)
{
   m.freq_sampling = 2*freq_max;       //Nyquist sampling rate
   m.freq = freq;
   m.freq_next = 0;
   
   m.cycle_ct = 0;
   m.cycle_max = m.freq_sampling/m.freq - 1;

   m.shape = WT_SQUARE;
   m.shape_next = WT_NONE;

   //Initialize the PWM DAC
   //Set highest frequency PWM DAC can produce, which determines the wrap count for the PWM
   dac_init(DAC_GPIO, /*dc=*/get_sample(), freq_max);     // PWM square wave generator, GPIO 27, variable DC


   //Set up periodic timer to write the DAC_PWM samples (negative for fixed intervals)
   static struct repeating_timer timer;
   add_repeating_timer_us(-1000000/(int)m.freq_sampling, periodic_timer_callback, NULL, &timer);
}




//Requests to change the frequency for the running waveform generator
//This will be processed by timer callback on the next PWM counter reset
bool fg_set_freq(int freq)
{
   //Max frequency that can be generated is determined by Nyquist rate sampling freq
   if (freq > m.freq_sampling/2) {
      printf("ERR: can't set function generator to %dhz, max is %dhz\r\n", freq, m.freq_sampling/2);
      return false;
   }

   m.freq_next = freq;
   return true;
}


//Requests to change the waveform shape for the running waveform generator
//This will be processed by timer callback on the next PWM counter reset
bool fg_set_shape(WAVEFORM_SHAPE shape)
{
   switch (shape) {
      case WT_SQUARE:
      case WT_SAWTOOTH:
      case WT_TRIANGLE:
      case WT_SINE:
         break;

      case WT_ARBITRARY:      //Currently not supported
         printf("ERR: set shape to arbitraty currently not supported\r\n");
         return false;

      default:
         printf("ERR: set shape to invalid value %d\r\n", shape);
         return false;
   }

   m.shape_next = shape;
   return true;
}





