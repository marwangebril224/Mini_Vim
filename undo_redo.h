<<<<<<< HEAD
<<<<<<< HEAD
//struct at undo_redo file
typedef struct{
    char changeHistory_undo[32][1024];
    int pre_row;
    int pre_col;
} snapShot;


void saveCopy(char (*point_buffer)[1024],int *row, int *col,int idxHistory ,cursor_t maxRow);
void read_undo(char (*point_buffer)[1024], int *row, int *col, int *idxHistory, cursor_t maxRow);
=======
//struct at undo_redo file
typedef struct{
    char changeHistory_undo[32][1024];
    int pre_row;
    int pre_col;
} snapShot;


void saveCopy(char (*point_buffer)[1024],int *row, int *col,int idxHistory ,cursor_t maxRow);
void read_undo(char (*point_buffer)[1024], int *row, int *col, int *idxHistory, cursor_t maxRow);
>>>>>>> 1defe54e054b086365c8df64bf58a5d5007cbc28
=======
//struct at undo_redo file
typedef struct{
    char changeHistory_undo[32][1024];
    int pre_row;
    int pre_col;
} snapShot;


void saveCopy(char (*point_buffer)[1024],int *row, int *col,int idxHistory ,cursor_t maxRow);
void read_undo(char (*point_buffer)[1024], int *row, int *col, int *idxHistory, cursor_t maxRow);
>>>>>>> 1defe54e054b086365c8df64bf58a5d5007cbc28
void read_redo(char (*point_buffer)[1024], int *row, int *col, int *idxHistory, cursor_t maxRow );