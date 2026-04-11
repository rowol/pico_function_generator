//
// FUNC_GEN.C
// Function generator using dac module
//

#include <stdio.h>
#include <stdbool.h>

#include "pico/stdlib.h"
//#include "pico/time.h"

#include "dac_pwm.h"



static struct 
{
   int freq_sampling;
   int freq_wav;
   int freq_next;
   
   int cycle_ct;
   int cycle_max;
} m;

    



static bool periodic_timer_callback(__unused struct repeating_timer *t)
{
   //For now, just hardcode a freq_wav sawtooth wave for testing
   dac_set((float)m.cycle_ct/m.cycle_max);

   if (++m.cycle_ct > m.cycle_max) {
      m.cycle_ct = 0;

      //If there was a request to change frequency, do it now
      if (m.freq_next > 0) {
         m.freq_wav  = m.freq_next;
         m.cycle_max = m.freq_sampling/m.freq_wav - 1;
         m.freq_next = 0;
      }
   }

   return true;         //Keep repeating 
}



void fg_init(int freq_sampling, int freq_wav)
{
   m.freq_sampling = freq_sampling;
   m.freq_wav = freq_wav;
   m.freq_next = 0;
   
   m.cycle_ct = 0;
   m.cycle_max = m.freq_sampling/m.freq_wav - 1;

   //Set up periodic timer to write the DAC_PWM samples (negative for fixed intervals)
   static struct repeating_timer timer;
   add_repeating_timer_us(-1000000/(int)m.freq_sampling, periodic_timer_callback, NULL, &timer);
}




//Requests to change the frequency for the running waveform generator
//This will be processed by timer callback on the next PWM counter reset
void fg_set_freq(int freq_wav)
{
   m.freq_next = freq_wav;   
}





