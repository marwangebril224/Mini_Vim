#include "main.h"


/*All work will be assumed to use 2d array!*/

void initTerminal(){
    for(int i = 0; i < 28; i++){
        printf("\e[0;34m");
        printf("~\n");
    }
}

void redrawLine(char s[][1024],int *row){
    move_cursor((*row), 1);
    printf("\033[2K");
    int maxCol = strlen(s[(*row) - 1]);
    for(int i = 0; i <= maxCol + 1; i++){
        if(s[(*row) - 1][i] == '\0') break;
        printf("%c", s[(*row) - 1][i]);
    }
    move_cursor((*row), 1);
}

/*Print charcters on the terminal*/
/*rows here mean rows of 2D array*/
void setTerminal(){
    /*set to fixed size*/
    printf("\033[8;32;120t");
    fflush(stdout);
    /*last row is the number of rows -1 (index starting at 1)*/    
    //int col = strlen(s[rows ]);
    /*Initialization of the terminal*/
    clear_screen();
    initTerminal();
    move_cursor(28, 1);
    printf("\e[0;30m");
    printf("Mode [Normal]");
    move_cursor(1, 1);
   //move_cursor(rows, col);
 }

 
// void counter(int rows , int col){
//     move_cursor(31, 1);
//     printf("rows: %d        |col: %d", rows, col);
// }


void updateFooterOfTerminal(int *col, int *row){
    move_cursor(29,1);
    printf("\033[2K");
    printf("rows: %d        |col: %d", (*row)+1, *col+1);
    printf("\033[%d;%dH", (*row)+1, *col+1);
    fflush(stdout);
}

/*maxRow means maxRow on the screen*/
/*row: rows of the terminal, col: col of the line*/
/*maxRow of the screen*/
void cusorMovementOnNormalMode(int key,char **s , int *row, int *col, int maxRow){
    size_t maxCol;
    if(key == 'h'){
        if(*col >= 1){
            (*col)--; 
            move_cursor((*row), *col);
        }
    }
    else if(key == 'l'){
        maxCol = strlen(s[(*row) ]);/*4 number of 2D array rows */
        if(*col <maxCol){
            (*col)++;
            move_cursor((*row), *col);
        }
    }
    else if(key == 'j'){
        if(*row <= maxRow){
            (*row)++;
            maxCol = strlen(s[(*row) ]);/*4 number of 2D array rows */
            if((*col) > maxCol) (*col) = maxCol;
            move_cursor((*row), *col);
        }
    }
    else if(key == 'k'){
        if(*row >= 1){
            (*row)--;
            maxCol = strlen(s[(*row) ]);/*4 number of 2D array rows */
            if((*col) >= maxCol) (*col) = maxCol;
            move_cursor((*row), *col);
        }
    }
    updateFooterOfTerminal  (col, row);
}

void insert_mode(int *row,int *col){
    move_cursor(28, 1);
    printf("\033[2K");
    printf("Mode [insert]");
    printf("\033[%d;%dH", (*row)+1, *col+1);
}

void normal_mode(int *row,int *col){
    move_cursor(28, 1);
    printf("\033[2K");
    printf("Mode [normal]");
printf("\033[%d;%dH", (*row)+1, *col+1);
}

<<<<<<< HEAD
<<<<<<< HEAD

=======
=======
>>>>>>> 1defe54e054b086365c8df64bf58a5d5007cbc28
void terminal(int cursorRow){
    for(int i = cursorRow + 1; i <= 27; i++){
        printf("~\n");
    }
<<<<<<< HEAD
}
>>>>>>> 1defe54e054b086365c8df64bf58a5d5007cbc28
=======
}
>>>>>>> 1defe54e054b086365c8df64bf58a5d5007cbc28
