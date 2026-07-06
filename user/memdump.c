#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

void memdump(char *fmt, char *data);

int
main(int argc, char *argv[])
{
  if(argc == 1){
    printf("Example 1:\n");
    int a[2] = { 61810, 2025 };
    memdump("ii", (char*) a);
    
    printf("Example 2:\n");
    memdump("S", "a string");
    
    printf("Example 3:\n");
    char *s = "another";
    memdump("s", (char *) &s);

    struct sss {
      char *ptr;
      int num1;
      short num2;
      char byte;
      char bytes[8];
    } example;
    
    example.ptr = "hello";
    example.num1 = 1819438967;
    example.num2 = 100;
    example.byte = 'z';
    strcpy(example.bytes, "xyzzy");
    
    printf("Example 4:\n");
    memdump("pihcS", (char*) &example);
    
    printf("Example 5:\n");
    memdump("sccccc", (char*) &example);
  } else if(argc == 2){
    // format in argv[1], up to 512 bytes of data from standard input.
    char data[512];
    int n = 0;
    memset(data, '\0', sizeof(data));
    while(n < sizeof(data)){
      int nn = read(0, data + n, sizeof(data) - n);
      if(nn <= 0)
        break;
      n += nn;
    }
    memdump(argv[1], data);
  } else {
    printf("Usage: memdump [format]\n");
    exit(1);
  }
  exit(0);
}

void
memdump(char *fmt, char *data)
{
  // Your code here.
    for(; *fmt && *data; ++fmt){
    	if(*fmt == 'i'){
	    char dst[4];
	    memcpy(dst, data, 4);
	    data = data + 4;
	    printf("%d\n", *((int *)dst));
	}else if(*fmt == 'p'){
	    char dst[8];
	    memcpy(dst, data, 8);
	    data = data + 8;
	    printf("%lx\n", *((long *)dst));
	}else if(*fmt == 'h'){
	    char dst[2];
	    memcpy(dst, data, 2);
	    data = data + 2;
	    printf("%d\n", *((short *)dst));
	}else if(*fmt == 'c'){
	    printf("%c\n", *data);
	    data = data + 1;
	}else if(*fmt == 's'){
	    char *dst;
	    memcpy((char *)&dst, data, 8);
	    data = data + 8;
	    printf("%s\n", dst);
	}else if(*fmt == 'S'){
	    printf("%s\n", data);
	    data = 0;
	}
    }
}
