#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
readline(int fd, char **line)
{
  int size = 128;
  int n = 0;
  int r;
  char ch;

  *line = malloc(size);

  if(*line == 0)
    return -1;

  while((r = read(fd, &ch, 1)) == 1){
    if(n == size){
      char *newbuf = malloc(size * 2);

      if(newbuf == 0){
        free(*line);
        *line = 0;
        return -1;
      }

      memmove(newbuf, *line, n);
      free(*line);
      *line = newbuf;
      size *= 2;
    }

    (*line)[n++] = ch;

    if(ch == '\n')
      break;
  }

  if(r < 0){
    free(*line);
    *line = 0;
    return -1;
  }

  return n;
}

void
printline(int number, char side, char *line, int n)
{
  printf("%d %c ", number, side);
  write(1, line, n);

  if(line[n-1] != '\n')
    printf("\n");
}

int
main(int argc, char *argv[])
{
  int fd1, fd2;
  int n1, n2;
  int number = 1;
  int different = 0;
  char *line1, *line2;

  if(argc == 2 && strcmp(argv[1], "?") == 0){
    printf("Usage: diff file1 file2\n");
    printf("Compare two files line by line.\n");
    exit(0);
  }

  if(argc != 3){
    fprintf(2, "Usage: diff file1 file2\n");
    exit(2);
  }

  fd1 = open(argv[1], O_RDONLY);

  if(fd1 < 0){
    fprintf(2, "diff: cannot open %s\n", argv[1]);
    exit(2);
  }

  fd2 = open(argv[2], O_RDONLY);

  if(fd2 < 0){
    fprintf(2, "diff: cannot open %s\n", argv[2]);
    close(fd1);
    exit(2);
  }

  while(1){
    n1 = readline(fd1, &line1);
    n2 = readline(fd2, &line2);

    if(n1 < 0 || n2 < 0){
      fprintf(2, "diff: read or memory error\n");
      if(line1)
        free(line1);
      if(line2)
        free(line2);
      close(fd1);
      close(fd2);
      exit(2);
    }

    if(n1 == 0 && n2 == 0){
      free(line1);
      free(line2);
      break;
    }

    if(n1 != n2 || memcmp(line1, line2, n1) != 0){
      different = 1;

      if(n1 > 0)
        printline(number, '<', line1, n1);

      if(n2 > 0)
        printline(number, '>', line2, n2);
    }

    free(line1);
    free(line2);
    number++;
  }

  if(!different)
    printf("Files are identical\n");

  close(fd1);
  close(fd2);

  exit(different);
}
