#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int main(int argc, char **argv)
{
    if(argc < 2){
    	printf("Usage: sixfive <file1> [file2 ...]\n");
	exit(1);
    }
	
    // possible to input multiple files
    for(int i = 1; i < argc; i++){
      int fd = open(argv[i], O_RDONLY);
      if(fd < 0){
        printf("open %s failed\n", argv[i]);
	continue;
      }

      char c;
      int num = 0;
      int in_numbers = 0;
      while(read(fd, &c, 1) == 1){
        if(c >= '0' && c <= '9'){
	  num = num * 10 + (c - '0');
	  in_numbers = 1;
	} else {
	  if(in_numbers && (num % 5 == 0 || num % 6 == 0)){
	    printf("%d\n", num);
	  }
	  num = 0;
	  in_numbers = 0;
	}
      }

      if(in_numbers && (num % 5 == 0 || num % 6 == 0)){
        printf("%d\n", num);
      }
      close(fd);
    }

    exit(0);
}
