<<<<<<< HEAD
<<<<<<< HEAD
#include"main.h"
#include"undo_redo.h"
#include"terminalHandler.h"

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
    row_col.flag_contant_file= false;
    rewind(fp);
  while((ch=fgetc(fp))!=EOF){
    row_col.flag_contant_file=true;
    if(ch=='\r') continue;  // prevent to move cursor to the beginning current line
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

void read_buf(cursor_t *cursor_cord,int len_line,char (*point_buffer)[1024],int *backspace,int ch){
  move_cursor(cursor_cord->x+1,cursor_cord->y+1); //aaaaaaaaaaaaaaaaamaaaaaaaaaaaaa
  printf("\033[K");
  for(int i=cursor_cord->y;i<=len_line;i++){
    putchar(point_buffer[cursor_cord->x][i]);
  }
  cursor_cord->y++;
  updateFooterOfTerminal(&cursor_cord->y, &cursor_cord->x);
  move_cursor(cursor_cord->x+1,cursor_cord->y+1);
}


void input_buff(char (*point_buffer)[1024] ,int *backspace,cursor_t *m){ // done 
  int ch;
  while((ch=read_key())!=EOF && ch!=VIM_KEY_ESC){
    int line_len=(int)strlen(point_buffer[m->x]);
    if(m->y<=line_len && line_len+1<1024){
      int tail_len=line_len-m->y+1; //aaaaaaaaaaaa aaaaaaaaaaaaa
      memmove(point_buffer[m->x]+m->y+1,point_buffer[m->x]+m->y,tail_len);
      *(point_buffer[m->x]+m->y) = ch;
      read_buf(m,line_len,point_buffer,backspace,ch);
    }
  } 
}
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
  int idxHistory=0; // idxHistory equal to zero mean no edit occur
  int number_changes=0; 
  
  FILE* fp = fopen(argv[1],"a+"); 
  if(fp==NULL){
    return 1;
  }
  setTerminal();    
  cursor_t after_read=read_file(point_buffer,fp,backspace);
  if(after_read.flag_contant_file){
    saveCopy( point_buffer, &after_read.x , &after_read.y, idxHistory ,after_read);
    idxHistory++;
    number_changes++;
  }
  updateFooterOfTerminal(&after_read.y,&after_read.x);  //to print the last char its row and col
  while(1){
    key=read_key();
    if(key==97){ //a
      insert_mode(&after_read.x,&after_read.y);
      input_buff(point_buffer,backspace,&after_read);
      saveCopy( point_buffer, &after_read.x , &after_read.y, idxHistory ,after_read);
      idxHistory++;
      number_changes++;
      normal_mode(&after_read.x,&after_read.y);
    }
    else if(key==104 || key==106 || key==107 || key==108){
      cusorMovementOnNormalMode(key,point_buffer,&after_read.x,&after_read.y,31);
    }
    else if(key==117){
      if(idxHistory==0){
        move_cursor(28, 1);
        printf("\033[2K");
        printf("Already at oldest change");
        printf("\033[%d;%dH", (after_read.x)+1, after_read.y+1);
        continue;
      }
      print_albuf( point_buffer, &after_read);
      read_undo(point_buffer,&after_read.x , &after_read.y, &idxHistory ,after_read); 
    
    }
    else if(key==VIM_KEY_CTRL_R){
      if(idxHistory+1>number_changes){
        move_cursor(28, 1);
        printf("\033[2K");
        printf("Already at newest change");
        printf("\033[%d;%dH", (after_read.x)+1, after_read.y+1);
        continue;
      }
      read_redo(point_buffer,&after_read.x,&after_read.y,&idxHistory,after_read);
    }
  }
  fflush(stdout);
  fclose(fp);

}
  
 
=======
#include"main.h"
#include"undo_redo.h"
#include"terminalHandler.h"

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
    row_col.flag_contant_file= false;
    rewind(fp);
  while((ch=fgetc(fp))!=EOF){
    row_col.flag_contant_file=true;
    if(ch=='\r') continue;  // prevent to move cursor to the beginning current line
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

void read_buf(cursor_t *cursor_cord,int len_line,char (*point_buffer)[1024],int *backspace,int ch){
  move_cursor(cursor_cord->x+1,cursor_cord->y+1); //aaaaaaaaaaaaaaaaamaaaaaaaaaaaaa
  printf("\033[K");
  for(int i=cursor_cord->y;i<=len_line;i++){
    putchar(point_buffer[cursor_cord->x][i]);
  }
  cursor_cord->y++;
  updateFooterOfTerminal(&cursor_cord->y, &cursor_cord->x);
  move_cursor(cursor_cord->x+1,cursor_cord->y+1);
}


void input_buff(char (*point_buffer)[1024] ,int *backspace,cursor_t *m){ // done 
  int ch;
  while((ch=read_key())!=EOF && ch!=VIM_KEY_ESC){
    int line_len=(int)strlen(point_buffer[m->x]);
    if(m->y<=line_len && line_len+1<1024){
      int tail_len=line_len-m->y+1; //aaaaaaaaaaaa aaaaaaaaaaaaa
      memmove(point_buffer[m->x]+m->y+1,point_buffer[m->x]+m->y,tail_len);
      *(point_buffer[m->x]+m->y) = ch;
      read_buf(m,line_len,point_buffer,backspace,ch);
    }
  } 
}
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
  int idxHistory=0; // idxHistory equal to zero mean no edit occur
  int number_changes=0; 
  
  FILE* fp = fopen(argv[1],"a+"); 
  if(fp==NULL){
    return 1;
  }
  setTerminal();    
  cursor_t after_read=read_file(point_buffer,fp,backspace);
  if(after_read.flag_contant_file){
    saveCopy( point_buffer, &after_read.x , &after_read.y, idxHistory ,after_read);
    idxHistory++;
    number_changes++;
  }
  updateFooterOfTerminal(&after_read.y,&after_read.x);  //to print the last char its row and col
  while(1){
    key=read_key();
    if(key==97){ //a
      insert_mode(&after_read.x,&after_read.y);
      input_buff(point_buffer,backspace,&after_read);
      saveCopy( point_buffer, &after_read.x , &after_read.y, idxHistory ,after_read);
      idxHistory++;
      number_changes++;
      normal_mode(&after_read.x,&after_read.y);
    }
    else if(key==104 || key==106 || key==107 || key==108){
      cusorMovementOnNormalMode(key,point_buffer,&after_read.x,&after_read.y,31);
    }
    else if(key==117){
      if(idxHistory==0){
        move_cursor(28, 1);
        printf("\033[2K");
        printf("Already at oldest change");
        printf("\033[%d;%dH", (after_read.x)+1, after_read.y+1);
        continue;
      }
      print_albuf( point_buffer, &after_read);
      read_undo(point_buffer,&after_read.x , &after_read.y, &idxHistory ,after_read); 
    
    }
    else if(key==VIM_KEY_CTRL_R){
      if(idxHistory+1>number_changes){
        move_cursor(28, 1);
        printf("\033[2K");
        printf("Already at newest change");
        printf("\033[%d;%dH", (after_read.x)+1, after_read.y+1);
        continue;
      }
      read_redo(point_buffer,&after_read.x,&after_read.y,&idxHistory,after_read);
    }
  }
  fflush(stdout);
  fclose(fp);

}
  
 
>>>>>>> 1defe54e054b086365c8df64bf58a5d5007cbc28
=======
#include"main.h"
#include"undo_redo.h"
#include"terminalHandler.h"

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
    row_col.flag_contant_file= false;
    rewind(fp);
  while((ch=fgetc(fp))!=EOF){
    row_col.flag_contant_file=true;
    if(ch=='\r') continue;  // prevent to move cursor to the beginning current line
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

void read_buf(cursor_t *cursor_cord,int len_line,char (*point_buffer)[1024],int *backspace,int ch){
  move_cursor(cursor_cord->x+1,cursor_cord->y+1); //aaaaaaaaaaaaaaaaamaaaaaaaaaaaaa
  printf("\033[K");
  for(int i=cursor_cord->y;i<=len_line;i++){
    putchar(point_buffer[cursor_cord->x][i]);
  }
  cursor_cord->y++;
  updateFooterOfTerminal(&cursor_cord->y, &cursor_cord->x);
  move_cursor(cursor_cord->x+1,cursor_cord->y+1);
}


void input_buff(char (*point_buffer)[1024] ,int *backspace,cursor_t *m){ // done 
  int ch;
  while((ch=read_key())!=EOF && ch!=VIM_KEY_ESC){
    int line_len=(int)strlen(point_buffer[m->x]);
    if(m->y<=line_len && line_len+1<1024){
      int tail_len=line_len-m->y+1; //aaaaaaaaaaaa aaaaaaaaaaaaa
      memmove(point_buffer[m->x]+m->y+1,point_buffer[m->x]+m->y,tail_len);
      *(point_buffer[m->x]+m->y) = ch;
      read_buf(m,line_len,point_buffer,backspace,ch);
    }
  } 
}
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
  int idxHistory=0; // idxHistory equal to zero mean no edit occur
  int number_changes=0; 
  
  FILE* fp = fopen(argv[1],"a+"); 
  if(fp==NULL){
    return 1;
  }
  setTerminal();    
  cursor_t after_read=read_file(point_buffer,fp,backspace);
  if(after_read.flag_contant_file){
    saveCopy( point_buffer, &after_read.x , &after_read.y, idxHistory ,after_read);
    idxHistory++;
    number_changes++;
  }
  updateFooterOfTerminal(&after_read.y,&after_read.x);  //to print the last char its row and col
  while(1){
    key=read_key();
    if(key==97){ //a
      insert_mode(&after_read.x,&after_read.y);
      input_buff(point_buffer,backspace,&after_read);
      saveCopy( point_buffer, &after_read.x , &after_read.y, idxHistory ,after_read);
      idxHistory++;
      number_changes++;
      normal_mode(&after_read.x,&after_read.y);
    }
    else if(key==104 || key==106 || key==107 || key==108){
      cusorMovementOnNormalMode(key,point_buffer,&after_read.x,&after_read.y,31);
    }
    else if(key==117){
      if(idxHistory==0){
        move_cursor(28, 1);
        printf("\033[2K");
        printf("Already at oldest change");
        printf("\033[%d;%dH", (after_read.x)+1, after_read.y+1);
        continue;
      }
      print_albuf( point_buffer, &after_read);
      read_undo(point_buffer,&after_read.x , &after_read.y, &idxHistory ,after_read); 
    
    }
    else if(key==VIM_KEY_CTRL_R){
      if(idxHistory+1>number_changes){
        move_cursor(28, 1);
        printf("\033[2K");
        printf("Already at newest change");
        printf("\033[%d;%dH", (after_read.x)+1, after_read.y+1);
        continue;
      }
      read_redo(point_buffer,&after_read.x,&after_read.y,&idxHistory,after_read);
    }
  }
  fflush(stdout);
  fclose(fp);

}
  
 
>>>>>>> 1defe54e054b086365c8df64bf58a5d5007cbc28
