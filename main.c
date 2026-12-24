#include<stdio.h>
#include"vim_io.h"
#include"terminalHandler.h"
typedef struct{
  int x; // row
  int y; // column
  char character;
  int idx;  // to use when read file 
} cursor_t;

void insert_line(char (*point_buffer)[1024],FILE* fp,cursor_t *m, int *backspace);
void cursor_moving(cursor_t *cursor_cord, int *backspace){
  if (cursor_cord->y > backspace[cursor_cord->x]-1) cursor_cord->y = backspace[cursor_cord->x]-1;
  if (cursor_cord->x ==0 ) {move_cursor(cursor_cord->x, cursor_cord->y+1);}
  else{move_cursor(cursor_cord->x+1, cursor_cord->y+1);}
}


cursor_t read_file(char (*point_buffer)[1024],FILE* fp,int *backspace){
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

void read_buf(cursor_t *cursor_cord,int len_line,char (*point_buffer)[1024],int *backspace){
  move_cursor(cursor_cord->x+1,cursor_cord->y+1);
  // printf("\033[K");
  for(int i=cursor_cord->y;i<=len_line;i++){
    putchar(point_buffer[cursor_cord->x][i]);
  }
  cursor_cord->y++;
  updateFooterOfTerminal(&cursor_cord->y, &cursor_cord->x);
  move_cursor(cursor_cord->x+1,cursor_cord->y+1);
}





void input_buff(char (*point_buffer)[1024] ,int *backspace,cursor_t *m , FILE* fp){ // done 
  int ch;
   //rewind(fp);
  while((ch=read_key())!=EOF && ch!=VIM_KEY_ESC){
    int line_len=(int)strlen(point_buffer[m->x]);
    if ( ch != '\n'){
      if(m->y<=line_len && line_len+1<1024){
        int tail_len=line_len-m->y+1;
        memmove(point_buffer[m->x]+m->y+1,point_buffer[m->x]+m->y,tail_len);
        *(point_buffer[m->x]+m->y) = ch;
        read_buf(m,line_len,point_buffer,backspace);
    }
    } else{
      insert_line(point_buffer,fp,m,backspace);
      updateFooterOfTerminal(&m->y, &m->x);
      move_cursor(m->x+1,m->y+1);
      fflush(stdout);
    }
  }
}

/*
void print_specific(cursor_t *m, char (*point_buffer)[1024]) {
  int last = 31;
  while (last >= 0 && point_buffer[last][0] == '\0') last--;

  for (int i = m->x; i < 27; i++) {
    move_cursor(i + 1, 1);
    printf("\033[2K");              // clear only this row
    if (i <= last || i == m->x + 1) printf("%s", point_buffer[i]);
    else printf("~");
  }
}
*/
void print_albuf(char (*point_buffer)[1024], cursor_t *m){
  int last = 31;
  while (last >= 0 && point_buffer[last][0] == '\0') last--;

  clear_screen();
  for (int i = 0; i < 32; i++){
    move_cursor(i + 1, 1);
    if (i <= last || i == m->x + 1) printf("%s", point_buffer[i]);
    else printf("~");
  }
  insert_mode(&m->x, &m->y);
  updateFooterOfTerminal(&m->y, &m->x);
  fflush(stdout);
}

void insert_line(char (*point_buffer)[1024],FILE* fp,cursor_t *m, int *backspace){
  int len = (int)strlen(point_buffer[m->x]);
  if (m->x >= 31) return;
  if (m->y > len) m->y = len;
  int tail_length = len - m->y;
  for(int i = 30 ; i > m->x ; i--){
    memmove(point_buffer[i+1],point_buffer[i] , sizeof(char)*1024);
  }
  memmove(point_buffer[m->x+1],point_buffer[m->x]+m->y , sizeof(char)*tail_length);
  *(point_buffer[m->x+1] + tail_length) = '\0';
  *(point_buffer[m->x] + m->y) = '\0';
  for(int i = 30 ; i > m->x ; i--){
    backspace[i+1] = backspace[i];
  }
  backspace[m->x+1] = tail_length;
  backspace[m->x] = m->y ;
  print_albuf(point_buffer , m);
  m->x += 1;
  m->y = 0;
  updateFooterOfTerminal(&m->y, &m->x);
  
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

  char point_buffer[32][1024]={0};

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
      input_buff(point_buffer,backspace,&after_read,fp);
      normal_mode(&after_read.x,&after_read.y);
    }
    else if(key==104 || key==106 || key==107 || key==108){
      cusorMovementOnNormalMode(key,point_buffer,&after_read.x,&after_read.y,31);
    }
  }
  fflush(stdout);
  //move_cursor(after_read.x,after_read.y);

}
  
 
