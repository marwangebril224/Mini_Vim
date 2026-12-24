

void setTerminal();
void counter(int rows , int col);
void updateFooterOfTerminal(int *col, int *row);
void cusorMovementOnNormalMode(int key,char **s , int *row, int *col, int maxRow);
void insert_mode(int *row,int *col);
void normal_mode(int *row,int *col);
void terminal(int cursorRow);