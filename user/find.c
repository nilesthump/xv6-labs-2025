#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "kernel/param.h"

char* fmtname(char *path)
{
    char *p;

    for(p = path + strlen(path); p >= path && *p != '/'; --p)
	;
    ++p;
    return p;
}

void find(char *root, char *target)
{
    char buf[512], *p;
    int fd;
    struct dirent de;
    struct stat st;

    if((fd = open(root, O_RDONLY)) < 0){
        fprintf(2, "find: cannot open %s\n", root);
	return;
    }

    if(fstat(fd, &st) < 0){
        fprintf(2, "find: cannot stat %s\n", root);
	close(fd);
	return;
    }

    switch(st.type){
        case T_DEVICE:
	case T_FILE:
	    if(!strcmp(target, fmtname(root)))
	        printf("%s\n", root);
	    break;

	case T_DIR:
	    if(strlen(root) + 1 + DIRSIZ + 1 > sizeof(buf)){
	       printf("find: root too long\n");
	       break;
	    }
	    strcpy(buf, root);
	    p = buf + strlen(buf);
	    *p++ = '/';
	    while(read(fd, &de, sizeof(de)) == sizeof(de)){
	        if(de.inum == 0 || !strcmp(".", de.name) || !strcmp("..", de.name))
		    continue;
		memmove(p, de.name, strlen(de.name));
		p[strlen(de.name)] = 0;
		if(stat(buf, &st) < 0){
		    printf("find: cannot stat %s\n", buf);
		    continue;
		}
		find(buf, target);
	    }
	    break;
    }
    close(fd);
}


int main(int argc, char **argv)
{
    if(argc < 3){
        fprintf(2, "nessary argument(s) loss\n");
	exit(1);
    }else if(argc >= 6 && !strcmp("-exec", argv[3])){
        char *sub_argv[MAXARG + 1];
	int i;
	for(i = 0; i < MAXARG && i + 4 < argc; ++i)
	    sub_argv[i] = argv[i + 4];
	sub_argv[i] = 0;

	int pid = fork();
	if(pid > 0){
	    wait((int *)0);
	}else if(pid == 0){
	    exec(argv[4], sub_argv);
	    printf("exec error\n");
	    exit(1);
	}else{
	    printf("fork error\n");
	}
    }

    find(argv[1], argv[2]);
    exit(0);
}
