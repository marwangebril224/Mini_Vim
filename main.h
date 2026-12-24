#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vim_io.h"
#include<stdbool.h>
#include"terminalHandler.h"


//struct at main file 
typedef struct{
  int x; // row
  int y; // column
  bool flag_contant_file ;
  int idx;  // to use when read file
} cursor_t;
//-------------------------------------------------------------

