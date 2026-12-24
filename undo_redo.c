<<<<<<< HEAD
#include"main.h"
typedef struct{
    char changeHistory_undo[32][1024];
    int pre_row;
    int pre_col;
} snapShot;


snapShot history[100];
void saveCopy(char (*point_buffer)[1024],int *row, int *col,int idxHistory ,cursor_t maxRow){
    if(row==NULL || col==NULL || point_buffer==NULL || idxHistory>=100 || idxHistory<0){
        return;
    }
    memset(history[idxHistory].changeHistory_undo,0,sizeof(history[idxHistory].changeHistory_undo));
    for(int i=0;i<=maxRow.idx ;i++){
        memmove(history[idxHistory].changeHistory_undo[i],point_buffer[i],strlen(point_buffer[i]));
    }
    history[idxHistory].pre_row=*row;
    history[idxHistory].pre_col=*col;

}


void read_undo(char (*point_buffer)[1024], int *row, int *col, int *idxHistory, cursor_t maxRow) {
    if (point_buffer == NULL || row == NULL || col == NULL || idxHistory == NULL) {
        return;
    }
    if (*idxHistory <= 0 || *idxHistory > 100) {
        return;
    }

    int target = *idxHistory - 1;

    memset(point_buffer, 0, sizeof(char[32][1024]));

    int limit = maxRow.idx + 1;
    if (limit > 32) limit = 32;
    if (limit < 0) limit = 0;

    for (int i = 0; i < limit; i++) {
        size_t len = strlen(history[target].changeHistory_undo[i]);
        if (len >= 1024) len = 1023;
        memmove(point_buffer[i], history[target].changeHistory_undo[i], len);
        point_buffer[i][len] = '\0';
    }
// for (int i = 0; i < limit; i++) {
  //   printf("\033[2K%s\n", point_buffer[i]);
// }
// fflush(stdout);

    *row = history[target].pre_row;
    *col = history[target].pre_col;
    *idxHistory = target;
}




void read_redo(char (*point_buffer)[1024], int *row, int *col, int *idxHistory, cursor_t maxRow ) {
    if (point_buffer == NULL || row == NULL || col == NULL || idxHistory == NULL) {
        return;
    }
    if (*idxHistory <= 0 || *idxHistory > 100) {
        return;
    }

    int target = *idxHistory + 1;

    memset(point_buffer, 0, sizeof(char[32][1024]));

    int limit = maxRow.idx + 1;
    if (limit > 32) limit = 32;
    if (limit < 0) limit = 0;

    for (int i = 0; i < limit; i++) {
        size_t len = strlen(history[target].changeHistory_undo[i]);
        if (len >= 1024) len = 1023;
        memmove(point_buffer[i], history[target].changeHistory_undo[i], len);
        point_buffer[i][len] = '\0';
    }
// for (int i = 0; i < limit; i++) {
 //    printf("\033[2K%s\n", point_buffer[i]);
// }
 //fflush(stdout);

    *row = history[target].pre_row;
    *col = history[target].pre_col;
    *idxHistory = target;
}


=======

#include"main.h"
typedef struct{
    char changeHistory_undo[32][1024];
    int pre_row;
    int pre_col;
} snapShot;


snapShot history[100];
void saveCopy(char (*point_buffer)[1024],int *row, int *col,int idxHistory ,cursor_t maxRow){
    if(row==NULL || col==NULL || point_buffer==NULL || idxHistory>=100 || idxHistory<0){
        return;
    }
    memset(history[idxHistory].changeHistory_undo,0,sizeof(history[idxHistory].changeHistory_undo));
    for(int i=0;i<=maxRow.idx ;i++){
        memmove(history[idxHistory].changeHistory_undo[i],point_buffer[i],strlen(point_buffer[i]));
    }
    history[idxHistory].pre_row=*row;
    history[idxHistory].pre_col=*col;

}


void read_undo(char (*point_buffer)[1024], int *row, int *col, int *idxHistory, cursor_t maxRow) {
    if (point_buffer == NULL || row == NULL || col == NULL || idxHistory == NULL) {
        return;
    }
    if (*idxHistory <= 0 || *idxHistory > 100) {
        return;
    }

    int target = *idxHistory - 1;

    memset(point_buffer, 0, sizeof(char[32][1024]));

    int limit = maxRow.idx + 1;
    if (limit > 32) limit = 32;
    if (limit < 0) limit = 0;

    for (int i = 0; i < limit; i++) {
        size_t len = strlen(history[target].changeHistory_undo[i]);
        if (len >= 1024) len = 1023;
        memmove(point_buffer[i], history[target].changeHistory_undo[i], len);
        point_buffer[i][len] = '\0';
    }
// for (int i = 0; i < limit; i++) {
  //   printf("\033[2K%s\n", point_buffer[i]);
// }
// fflush(stdout);

    *row = history[target].pre_row;
    *col = history[target].pre_col;
    *idxHistory = target;
}




void read_redo(char (*point_buffer)[1024], int *row, int *col, int *idxHistory, cursor_t maxRow ) {
    if (point_buffer == NULL || row == NULL || col == NULL || idxHistory == NULL) {
        return;
    }
    if (*idxHistory <= 0 || *idxHistory > 100) {
        return;
    }

    int target = *idxHistory + 1;

    memset(point_buffer, 0, sizeof(char[32][1024]));

    int limit = maxRow.idx + 1;
    if (limit > 32) limit = 32;
    if (limit < 0) limit = 0;

    for (int i = 0; i < limit; i++) {
        size_t len = strlen(history[target].changeHistory_undo[i]);
        if (len >= 1024) len = 1023;
        memmove(point_buffer[i], history[target].changeHistory_undo[i], len);
        point_buffer[i][len] = '\0';
    }
// for (int i = 0; i < limit; i++) {
 //    printf("\033[2K%s\n", point_buffer[i]);
// }
 //fflush(stdout);

    *row = history[target].pre_row;
    *col = history[target].pre_col;
    *idxHistory = target;
}


>>>>>>> 1defe54e054b086365c8df64bf58a5d5007cbc28
=======

#include"main.h"
typedef struct{
    char changeHistory_undo[32][1024];
    int pre_row;
    int pre_col;
} snapShot;


snapShot history[100];
void saveCopy(char (*point_buffer)[1024],int *row, int *col,int idxHistory ,cursor_t maxRow){
    if(row==NULL || col==NULL || point_buffer==NULL || idxHistory>=100 || idxHistory<0){
        return;
    }
    memset(history[idxHistory].changeHistory_undo,0,sizeof(history[idxHistory].changeHistory_undo));
    for(int i=0;i<=maxRow.idx ;i++){
        memmove(history[idxHistory].changeHistory_undo[i],point_buffer[i],strlen(point_buffer[i]));
    }
    history[idxHistory].pre_row=*row;
    history[idxHistory].pre_col=*col;

}


void read_undo(char (*point_buffer)[1024], int *row, int *col, int *idxHistory, cursor_t maxRow) {
    if (point_buffer == NULL || row == NULL || col == NULL || idxHistory == NULL) {
        return;
    }
    if (*idxHistory <= 0 || *idxHistory > 100) {
        return;
    }

    int target = *idxHistory - 1;

    memset(point_buffer, 0, sizeof(char[32][1024]));

    int limit = maxRow.idx + 1;
    if (limit > 32) limit = 32;
    if (limit < 0) limit = 0;

    for (int i = 0; i < limit; i++) {
        size_t len = strlen(history[target].changeHistory_undo[i]);
        if (len >= 1024) len = 1023;
        memmove(point_buffer[i], history[target].changeHistory_undo[i], len);
        point_buffer[i][len] = '\0';
    }
// for (int i = 0; i < limit; i++) {
  //   printf("\033[2K%s\n", point_buffer[i]);
// }
// fflush(stdout);

    *row = history[target].pre_row;
    *col = history[target].pre_col;
    *idxHistory = target;
}




void read_redo(char (*point_buffer)[1024], int *row, int *col, int *idxHistory, cursor_t maxRow ) {
    if (point_buffer == NULL || row == NULL || col == NULL || idxHistory == NULL) {
        return;
    }
    if (*idxHistory <= 0 || *idxHistory > 100) {
        return;
    }

    int target = *idxHistory + 1;

    memset(point_buffer, 0, sizeof(char[32][1024]));

    int limit = maxRow.idx + 1;
    if (limit > 32) limit = 32;
    if (limit < 0) limit = 0;

    for (int i = 0; i < limit; i++) {
        size_t len = strlen(history[target].changeHistory_undo[i]);
        if (len >= 1024) len = 1023;
        memmove(point_buffer[i], history[target].changeHistory_undo[i], len);
        point_buffer[i][len] = '\0';
    }
// for (int i = 0; i < limit; i++) {
 //    printf("\033[2K%s\n", point_buffer[i]);
// }
 //fflush(stdout);

    *row = history[target].pre_row;
    *col = history[target].pre_col;
    *idxHistory = target;
}


>>>>>>> 1defe54e054b086365c8df64bf58a5d5007cbc28
