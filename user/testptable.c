#include "kernel/types.h"
#include "kernel/pstat.h"
#include "user/user.h"

struct pstat table[64];

int
main(void)
{
  printf("Valid arguments: %d\n", getptable(table, 64));
  printf("Zero nproc: %d\n", getptable(table, 0));
  printf("Negative nproc: %d\n", getptable(table, -1));
  printf("Null buffer: %d\n", getptable(0, 64));
  printf("Invalid address: %d\n",
         getptable((struct pstat *)-1, 64));

  exit(0);
}

