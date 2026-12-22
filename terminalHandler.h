#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vim_io.h"

void printFile(char s[][1024], int rows);
void counter(int rows , int col);
void updateFooterOfTerminal(int *col, int *row);
void cusorMovementOnNormalMode(int key,char s[][1024] , int *row, int *col, int maxRow);
void insert_mode(int *row,int *col);
void normal_mode(int *row,int *col);