#include "kernel/types.h"
#include "kernel/datetime.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  struct datetime dt;

  if(argc == 2 && strcmp(argv[1], "?") == 0){
    printf("Usage: datetime\n");
    exit(0);
  }

  if(argc != 1){
    fprintf(2, "Usage: datetime\n");
    exit(1);
  }

  if(datetime(&dt) < 0){
    fprintf(2, "datetime: failed\n");
    exit(1);
  }

  printf("Date: %d/%d/%d\n",
         dt.day, dt.month, dt.year);

  printf("Time (UTC): %d:%d:%d\n",
         dt.hour, dt.minute, dt.second);

  exit(0);
}
