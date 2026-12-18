#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int src, dest, n;
  char buf[512];
  struct stat srcstat, deststat;

  if(argc == 2 && strcmp(argv[1], "?") == 0){
    printf("Usage: cp source destination\n");
    printf("Copy a file from source to destination.\n");
    exit(0);
  }

  if(argc != 3){
    fprintf(2, "Usage: cp source destination\n");
    exit(1);
  }

  src = open(argv[1], O_RDONLY);

  if(src < 0){
    fprintf(2, "cp: cannot open source file\n");
    exit(1);
  }

  if(fstat(src, &srcstat) < 0 || srcstat.type != T_FILE){
    fprintf(2, "cp: invalid source file\n");
    close(src);
    exit(1);
  }

  if(stat(argv[2], &deststat) == 0){
    if(srcstat.dev == deststat.dev &&
       srcstat.ino == deststat.ino){
      fprintf(2, "cp: source and destination are the same file\n");
      close(src);
      exit(1);
    }
  }

  dest = open(argv[2], O_WRONLY | O_CREATE | O_TRUNC);

  if(dest < 0){
    fprintf(2, "cp: cannot open destination file\n");
    close(src);
    exit(1);
  }

  while((n = read(src, buf, sizeof(buf))) > 0){
    if(write(dest, buf, n) != n){
      fprintf(2, "cp: write error\n");
      close(src);
      close(dest);
      exit(1);
    }
  }

  if(n < 0){
    fprintf(2, "cp: read error\n");
    close(src);
    close(dest);
    exit(1);
  }

  close(src);
  close(dest);

  exit(0);
}
