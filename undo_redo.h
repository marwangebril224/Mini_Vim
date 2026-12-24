//struct at undo_redo file
typedef struct{
    char changeHistory_undo[32][1024];
    int pre_row;
    int pre_col;
} snapShot;


void saveCopy(char (*point_buffer)[1024],int *row, int *col,int idxHistory ,cursor_t maxRow);
void read_undo(char (*point_buffer)[1024], int *row, int *col, int *idxHistory, cursor_t maxRow);
void read_redo(char (*point_buffer)[1024], int *row, int *col, int *idxHistory, cursor_t maxRow );