#include<stdio.h>
#include"vim_io.h"
#include"terminalHandler.h"
typedef struct{
  int x; // row
  int y; // column
  char character;
  int idx;  // to use when read file
} cursor_t;

void cursor_moving(cursor_t *cursor_cord, int *backspace){
  if (cursor_cord->y > backspace[cursor_cord->x]-1) cursor_cord->y = backspace[cursor_cord->x]-1;
  if (cursor_cord->x ==0 ) {move_cursor(cursor_cord->x, cursor_cord->y+1);}
  else{move_cursor(cursor_cord->x+1, cursor_cord->y+1);}
}

cursor_t read_file(char **point_buffer,FILE* fp,int *backspace){
    int ch;
    cursor_t row_col;
    row_col.x=0;
    row_col.y=0;
    row_col.idx=0;
    rewind(fp);
  while((ch=fgetc(fp))!=EOF){
    if(ch=='\r') continue;  // prevent to move cursor to yhe beginning current line
    *(point_buffer[row_col.x]+row_col.y)=ch;
    if(ch=='\n'){
      *(point_buffer[row_col.x]+row_col.y)='\0';
      backspace[row_col.idx++]=row_col.y;
      row_col.x++;
      row_col.y=0;
    }
    else{
      row_col.y++;
    }
    printf("%c",ch);
    fflush(stdout);
  }
   *(point_buffer[row_col.x]+row_col.y)='\0';
  return row_col;

}


void read_buf(cursor_t *cursor_cord,int len_line,char **point_buffer,int *backspace,int ch){
  move_cursor(cursor_cord->x+1,cursor_cord->y+1);
  printf("\033[K");
  for(int i=cursor_cord->y;i<=len_line;i++){
    putchar(point_buffer[cursor_cord->x][i]);
  }
  cursor_cord->y++;
  updateFooterOfTerminal(&cursor_cord->y, &cursor_cord->x);
  move_cursor(cursor_cord->x+1,cursor_cord->y+1);
}





void input_buff(char **point_buffer ,int *backspace,cursor_t *m){ // done 
  int ch;
   //rewind(fp);
  while((ch=read_key())!=EOF && ch!=VIM_KEY_ESC){
    int line_len=(int)strlen(point_buffer[m->x]);
    if(m->y<=line_len && line_len+1<1024){
      int tail_len=line_len-m->y+1;
      memmove(point_buffer[m->x]+m->y+1,point_buffer[m->x]+m->y,tail_len);
      *(point_buffer[m->x]+m->y) = ch;
      read_buf(m,line_len,point_buffer,backspace,ch);
    }
//     if (ch == '\n'){
//       m.x++;
//       backspace[m.idx++]=m.y;
//       m.y = 0;
//     } else {
//      m.y++;
//     }
//     updateFooterOfTerminal(&m.y,&m.x);
//     printf("%c",ch);
//   }
//   backspace[m.idx]=m.y;
//   *(point_buffer[m.x]+m.y) = ch;
}
}

int bufferRowIcrement(char ***point_buffer, int *numberRow){/*row */
  int old_rows = *numberRow;
  char **tmp = realloc(*point_buffer, (*numberRow) * 2 * sizeof(*tmp)); /*size of pointers*/
  if(tmp == NULL){
    return 0;
  }
  *point_buffer = tmp;
  for(int i = old_rows; i < (*numberRow) * 2; i++){
    (*point_buffer)[i] = malloc(1024 * sizeof(char));
    if((*point_buffer)[i] == NULL){
      for(int j = old_rows; j < i; j++){
        free((*point_buffer)[j]);
        (*point_buffer)[j] = NULL;
      }
      return 0;
    }
  }

  (*numberRow) *= 2;

  return 1;
}

void save(FILE *fp, char **point_buffer, int numberRow){
  for(int i = 0; i < numberRow; i++){
    fprintf(fp, "%s", point_buffer[i]);
  }
}


int main(int argc,char *argv[]){
  if(argc<2){
    printf("Error : First : Entre the file name");
    return 0;
  }
  vim_init();
  int key ;

  //backspace store the last column reach before press entre n
  int backspace[100] = {0};

  int numberRows = 32;
  char **point_buffer = malloc(32 * sizeof(*point_buffer));
  for(int i = 0; i < 32; i++){
    point_buffer[i] = malloc(1024 * sizeof(char)); /*size of a character*/
  }

  int idx=0;
  
  FILE* fp = fopen(argv[1],"a+"); 
  if(fp==NULL){
    return 1;
  }
  printFile();    
  cursor_t after_read=read_file(point_buffer,fp,backspace);
  updateFooterOfTerminal(&after_read.y,&after_read.x);  //to print the last char its row and col
  while(1){
    key=read_key();
    if(key==97){
      insert_mode(&after_read.x,&after_read.y);
      input_buff(point_buffer,backspace,&after_read);
      normal_mode(&after_read.x,&after_read.y);
    }
    else if(key==104 || key==106 || key==107 || key==108){
      cusorMovementOnNormalMode(key,point_buffer,&after_read.x,&after_read.y,31);
    }

    if(key == '*'){
      break;
    } 
  }
  save(fp, point_buffer, numberRows);
  fclose(fp);
  for(int i = 0; i < numberRows; i++){
    free(point_buffer[i]);
  }
  free(point_buffer);
  clear_screen();
  move_cursor(1, 1);
  fflush(stdout);
}
