#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if(argc == 2 && strcmp(argv[1], "?") == 0){
    printf("Usage: uptime\n");
    exit(0);
  }

  if(argc != 1){
    fprintf(2, "Usage: uptime\n");
    exit(1);
  }

  printf("Uptime: %d ticks\n", uptime());

  exit(0);
}
