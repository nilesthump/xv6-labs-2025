#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "kernel/param.h"
#define NULL 0

void find(char *path, char *filename, char *tip_comm, char *command, char *parameter)
{
    char buf[512], *p;
    int fd;
    struct dirent de;
    struct stat st;

    if((fd = open(path, O_RDONLY)) < 0){
        fprintf(2, "find: cannot open %s\n", path);
	return;
    }

    if(fstat(fd, &st) < 0){
        fprintf(2, "find: cannot stat %s\n", path);
	close(fd);
	return;
    }

    if(st.type == T_FILE){
      char *name = path + strlen(path);
      while(name >= path && *name != '/')
	name--;
      name++;

      if(strcmp(name, filename) == 0){
        if(tip_comm == NULL){
	  printf("%s\n", path);
	  return;
	}

	int pid = fork();
	if(pid > 0){
	  wait(0);
	} else if(pid == 0){
	  if(parameter != NULL){
	    char *argv_s[] = { command, parameter, path, 0 };
	    exec(command, argv_s);
	  } else{
	    char *argv_s[] = { command, path, 0 };
	    exec(command, argv_s);
	  }
	  exit(1);
	}
      }
      close(fd);
      return;
    }

    if(st.type == T_DIR){
      if(strlen(path) + 1 + DIRSIZ + 1 > sizeof(buf)){
        fprintf(2, "find: path too long\n");
	close(fd);
	return;
      }
      strcpy(buf, path);
      p = buf + strlen(buf);
      *p++ = '/';

      while(read(fd, &de, sizeof(de)) == sizeof(de)){
        if(de.inum == 0){
	  continue;
	}

	if(strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0){
	  continue;
	}

	memmove(p, de.name, DIRSIZ);
	p[DIRSIZ] = 0;

	find(buf, filename, tip_comm, command, parameter);
      }
    }
    close(fd);
}


int main(int argc, char **argv)
{
    if(argc == 6 && strcmp(argv[3], "-exec") == 0){
      find(argv[1], argv[2], argv[3], argv[4], argv[5]);
      exit(0);
    }

    find(argv[1], argv[2], NULL, NULL, NULL);
    exit(0);
}
