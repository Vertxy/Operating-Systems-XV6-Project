#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/pstat.h"
#include "user/user.h"

struct pstat table[NPROC];

int
main(int argc, char *argv[])
{
  int i;

  if (getptable(table, NPROC) == 0) {
    printf("ps: failed to retrieve process table\n");
    exit(1);
  }

  printf("PID\tPPID\tSTATE\t\tSIZE\tNAME\n");

  for (i = 0; i < NPROC; i++) {
    if (table[i].pid == 0)
      continue;

    printf("%d\t%d\t%s\t%d\t%s\n",
           table[i].pid,
           table[i].pid == getpid() ? getppid() : table[i].ppid,
           table[i].state,
           (int)table[i].size,
           table[i].name);
  }

  exit(0);
}

