//
// DAC_PWM.C
// Uses PWM to generate an output voltage via LPF
// Used for testing ADC and audio streaming modules
//

#include <stdio.h>

#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"

#include "dac_pwm.h"




static struct 
{
   uint  gpio;
   uint  slice;
   uint  wrap;
   float level;     //Current output voltage, normalized 
} m;

    


//Init sets highest frequency PWM can produce
bool dac_init(uint gpio, float level, int freq_highest)
{
   m.gpio = gpio;
   m.level = level;

   // Setup PWM pin
   gpio_set_function(m.gpio, GPIO_FUNC_PWM);
   m.slice = pwm_gpio_to_slice_num(m.gpio);

   //PWM config is free-running at system clock speed (125Mhz), no phase correction, wrapping at 0xffff,
   //with standard polarities for channels A and B.
   pwm_config config = pwm_get_default_config();

   //To set the wrap for the highest frequency we'd like to produce, we'd like the PWM cycle to run at
   //twice the highest frequency (i.e. Nyquist sampling rate)
   m.wrap = clock_get_hz(clk_sys)/(freq_highest*2);
   if (m.wrap >= 1<<16)                   //Sanity check
      return false;
// m.wrap = m.wrap/2*2;                   //Wrap should be even 
   config.top = m.wrap-1;
    
   pwm_init(m.slice, &config, false);
   dac_set(level);

   pwm_set_enabled(m.slice, true);        // Start running
   return true;
}



void dac_set(float level)
{
   assert(0<=level && level<=1.0);

   pwm_set_gpio_level(m.gpio, level * m.wrap);  // Set duty cycle to output level
   m.level = level;
}




