//
// MAIN.C
//


#include <stdio.h>
#include <stdint.h>

#include <pico/stdlib.h>

#include "dac_pwm.h"


#define DAC_GPIO   27


int main(int, const char*)
{
   float value = 0.01;
   
   stdio_init_all();

   printf("DAC_PWM test, setting value to %f\r", value);
   
   dac_init(DAC_GPIO, value);        // PWM square wave generator, GPIO 27, variable DC
// dac_set(value);


   //Set up timer to write the DAC_PWM samples
   
   for (;;)
      ;
   
   return 0;
}

