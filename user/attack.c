#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"
#include "kernel/riscv.h"
#define DATASIZE (8 * 4096)

int
main(int argc, char *argv[])
{
  // Your code here.
  char *buf = sbrk(DATASIZE);
  char ch[DATASIZE / 4];
  int j = 0;

  for(int i = 0; i < DATASIZE; ++i){
    char c = buf[i];
    if(c == '\0' && (j >= 2 && j < DATASIZE / 4)){
      ch[j++] = c;
      printf("%s\n", ch);

      break;
    }else if(((c >= 'a' && c <= 'z')
	    || (c >= 'A' && c <= 'Z')
	    || (c >= '0' && c <= '9'))
	    && j < DATASIZE / 4){
      ch[j++] = c;
    }else{
      j = 0;
    }
  }

  exit(1);
}
