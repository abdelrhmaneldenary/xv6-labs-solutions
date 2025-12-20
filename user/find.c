#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

void
find(char *path,char*name)
{
  char buf[512], *p;
  int fd;
  struct dirent de;
  struct stat st;

  if((fd = open(path, 0)) < 0){
    fprintf(2, "find: cannot open %s\n", path);
    return;
  }

  if(fstat(fd, &st) < 0){
    fprintf(2, "find: cannot stat %s\n", path);
    close(fd);
    return;
  }


  for(p=path+strlen(path); p >= path && *p != '/'; p--)
    ;
  p++;

  if(st.type==T_FILE){
    if(strcmp(p,name)==0){      
      printf("%s\n",path);
    }
  }
  else{
    if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
      printf("ls: path too long\n");
      return;
    }
    strcpy(buf, path);
    p = buf+strlen(buf);
    *p++ = '/';
    while(read(fd,&de,sizeof(de))==sizeof(de)){
        if(de.inum == 0) continue;
        if(strcmp(de.name,".")==0||strcmp(de.name,"..")==0){
                continue;
        }
        else{
            memmove(p, de.name, sizeof(de.name));
            p[DIRSIZ] = 0;
            if(stat(buf, &st) < 0){
              printf("find: cannot stat %s\n", buf);
              continue;
            }
            if(st.type==T_FILE){
                if(strcmp(p,name)==0){
                  printf("%s\n",buf);
                }
              }
              else if(st.type==T_DIR){
                  find(buf,name);
              }
        }
    }
    close(fd);
  }

}

int
main(int argc, char *argv[])
{

  if(argc != 3){
    printf("the number of arguments is wrong try find <path> <name>\n");
    exit(0);
  }
  find(argv[1],argv[2]);
  exit(0);
}
