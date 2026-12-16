#ifndef PSTAT_H
#define PSTAT_H

struct pstat {
  int pid;
  int ppid;
  char state[16];
  uint64 size;
  char name[16];
};

#endif
