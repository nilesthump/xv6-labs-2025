#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int main(int argc, char **argv)
{
    if(argc < 2){
    	fprintf(2, "nessary argument loss\n");
	exit(1);
    }
	
    int n = open(argv[1], O_RDONLY);
    char buf[512] = " ";
    read(n, buf + 1, sizeof(buf) - 1);
    const char *p = (const char *)buf;
    for(; *p; ++p){
    	if(0 != strchr(" -\r\t\n./,", *p)){
	    int num = atoi(p + 1);
	    if(num % 5 == 0 || num % 6 == 0){
	    	printf("%d\n", num);
	    }
	}
    }
    exit(0);
}
