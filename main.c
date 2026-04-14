//
// MAIN.C
// Function generator, controlled by serial debug monitor
//

#include <stdio.h>
#include <stdint.h>

#include "pico/stdlib.h"

#include "func_gen.h"
#include "dbgmon.h"



const int FG_HIGHEST_FREQ = 20000;             // Set highest frequency function generator can produce
const int FG_FREQ = 5000;                      // Initial function generator frequency


int main(int, const char*)
{
   float value = 0.50;
   
   stdio_init_all();

   fg_init(FG_HIGHEST_FREQ, FG_FREQ);  // Start function generator

   dbm_init();                         // Start the serial debug monitor

   //Function generator's timer runs in interrupt context
   for (;;) {
      dbm_processChar();               // Debug monitor process
   }
   
   return 0;
}

