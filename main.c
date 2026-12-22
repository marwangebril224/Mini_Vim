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

// void cursor(int key, int *x , int *y , int*backspace){ 
//   switch(key){
//     case VIM_KEY_UP:
//       if (*x>0)*x -= 1;
//       break;
//     case VIM_KEY_DOWN:
//       if (*x<100) *x += 1;
//       break;
//     case VIM_KEY_LEFT:
//       if (*y>0) *y -= 1;
//       break;
//     case VIM_KEY_RIGHT:
//       if (*y<100) *y += 1;
//       break;
//     case VIM_KEY_END:
//       *y = backspace[*x]-1;
//       break;
//     default:

//   }
// }
cursor_t read_file(char (*point_buffer)[1024],FILE* fp,int *backspace){
    int ch;
    cursor_t row_col;
    row_col.x=1;
    row_col.y=1;
    row_col.idx=0;
    rewind(fp);
  while((ch=fgetc(fp))!=EOF){
    if(ch=='\r') continue;
    *(point_buffer[row_col.x]+row_col.y)=ch;
    if(ch=='\n'){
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
  return row_col;

}


void input_buff(char (*point_buffer)[1024] ,int *backspace,cursor_t m){ // done 
  int ch;
  //rewind(fp);
  while((ch=read_key())!=EOF && ch!=VIM_KEY_ESC){
    *(point_buffer[m.x]+m.y) = ch;
    if (ch == '\n'){
      m.x++;
      backspace[m.idx++]=m.y;
      m.y = 0;
    } else {
      m.y++;
    }
    updateFooterOfTerminal(&m.y,&m.x);
    printf("%c",ch);
  }
  backspace[m.idx]=m.y;
  *(point_buffer[m.x]+m.y) = ch;
}




// void output_buff(char (*point_buffer)[1024], cursor_t *cursor_cord, int *backspace){
//   int row = 0,column = 0;
//   clear_screen();
//   while(*(point_buffer[row]+column) != EOF){
    
//     putchar(*(point_buffer[row]+column));
//     if (*(point_buffer[row]+column) == '\n'){
//       row++;
//       column = 0;
//     } else {
//       column++;
//     }
//   }
//   cursor_moving(cursor_cord,backspace);
//   fflush(stdout);
// }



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
  printFile(point_buffer,32);
  cursor_t after_read=read_file(point_buffer,fp,backspace);
  updateFooterOfTerminal(&after_read.y,&after_read.x);
  while(1){
    key=read_key();
    cusorMovementOnNormalMode(key,point_buffer,&after_read.x,&after_read.y,32);
    if(key==97){
      insert_mode(&after_read.x,&after_read.y);
      input_buff(point_buffer,backspace,after_read);
      normal_mode(&after_read.x,&after_read.y);
    }
  }
  fflush(stdout);
  move_cursor(after_read.x,after_read.y);

  
  
 
  // output_buff(point_buffer,&cursor_cord,backspace);

  // while(( key = read_key())!= VIM_KEY_ESC){
  //   cusorMovementOnNormalMode(key,point_buffer,&cursor_cord.x,&cursor_cord.y,100);
  // }
  
  fclose(fp);
  return 0;
} /* 0 2 3 4 5 6  column y
     2
     3
     4
     5
     6
     row x
  */