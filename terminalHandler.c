#include "terminalHandler.h"

/*All work will be assumed to use 2d array!*/

void initTerminal(){
    for(int i = 0; i < 30; i++){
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
void printFile(char s[][1024], int rows){
    /*set to fixed size*/
    printf("\033[8;32;120t");
    fflush(stdout);
    /*last row is the number of rows -1 (index starting at 0)*/
    int col = strlen(s[rows - 1]);
    /*Initialization of the terminal*/
    clear_screen();
    initTerminal();
    move_cursor(31, 1);
    printf("\e[0;30m");
    printf("Mode [Normal]\n");
    move_cursor(1, 1);
    /*Iterate over each row */
//     int i, j;
//     for(i = 0; i < rows; i++){
//         /*Iterarte over each element in the row*/
//         printf("\033[2K");
//         printf("\e[0;30m");
//         for(j = 0; j < 1024; j++){
//             if(s[i][j] == '\0') break;
//             printf("%c", s[i][j]);
//         }
//     }
//     /*+3 due to the three printf*/
//     move_cursor(rows, col);
 }

 
void counter(int rows , int col){
    move_cursor(31, 1);
    printf("rows: %d        |col: %d", rows, col);
}


void updateFooterOfTerminal(int *col, int *row){
    move_cursor(32, 1);
    printf("\033[2K");
    printf("rows: %d        |col: %d", (*row), *col);
    printf("\033[%d;%dH", (*row), *col);
    fflush(stdout);
}

/*maxRow means maxRow on the screen*/
/*row: rows of the terminal, col: col of the line*/
/*maxRow of the screen*/
void cusorMovementOnNormalMode(int key,char s[][1024] , int *row, int *col, int maxRow){
    int maxCol;
    if(key == 'h'){
        if(*col > 1){
            (*col)--; 
            move_cursor((*row), *col);
        }
    }
    else if(key == 'l'){
        maxCol = strlen(s[(*row) - 1]);/*4 number of 2D array rows */
        if(*col < maxCol){
            (*col)++;
            move_cursor((*row), *col);
        }
    }
    else if(key == 'j'){
        if(*row < maxRow){
            (*row)++;
            maxCol = strlen(s[(*row) - 1]);/*4 number of 2D array rows */
            if((*col) > maxCol) (*col) = maxCol;
            move_cursor((*row), *col);
        }
    }
    else if(key == 'k'){
        if(*row > 1){
            (*row)--;
            maxCol = strlen(s[(*row) - 1]);/*4 number of 2D array rows */
            if((*col) > maxCol) (*col) = maxCol;
            move_cursor((*row), *col);
        }
    }
    updateFooterOfTerminal  (col, row);
}

void insert_mode(int *row,int *col){
      move_cursor(31, 1);
      printf("\033[2K");
      printf("Mode [insert]\n");
      move_cursor(*row,*col);
}

void normal_mode(int *row,int *col){
    move_cursor(31, 1);
    printf("\033[2K");
    printf("Mode [normal]\n");
    move_cursor(*row,*col);

}

// /*For test only!*/
// int main(){
//     int running = 1;
//     char s[][1024] = {
//         "Hello, Mini Vim\n",
//         "I love c progarmming language\n",
//         "No body cares about how you feel\n",
//         "Engineering faculty\n",
//         "Help! Help!\n"
//     };
//     int col = strlen(s[4]);/*Last col in the last row*/
//     int maxRow = 5;/*number of rows in the 2D array + 3 (header lines)*/
//     int row = 5;
//     /*Initialize cursor in the first col of the first line*/
//     move_cursor(1, 1);
//     /*Print content*/
//     printFile(s, 5);
//     /*Event loop*/
//     while(running){
//         int key = read_key();
//         if(key == VIM_KEY_ESC) break;
//         cusorMovementOnNormalMode(key, s, &row, &col, maxRow);
//     }
//     printf("\033[2J");
//     fflush(stdout);
//     clear_screen();
//     move_cursor(1, 1);
//     return 0;
// }