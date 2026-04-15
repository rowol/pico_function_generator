//
// DBGMSG.C
// Debug output and input
//


#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>

#include "dbgmsg.h"


void db_outChar(char c)        {putchar(c);}
void db_outStr(const char* sz) {printf("%s", sz);}
void db_outMsg(const char* sz) {printf("%s\r\n", sz);}

bool db_getChar(char* p)
{
   int c = getchar();
   if (c == EOF)
      return false;
   
   *p = (char)c;
   return true;
}






