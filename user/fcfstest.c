#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int pid;

  printf("FCFS scheduling test\n");

  for(int i = 0; i < 3; i++){
    pid = fork();

    if(pid < 0){
      fprintf(2, "Fork failed\n");
      exit(1);
    }

    if(pid == 0){
      printf("Process %d started (PID: %d)\n",
             i + 1, getpid());

      for(volatile int j = 0;
          j < 100000000 * (3 - i); j++){
        // Simulate CPU-bound work.
      }

      printf("Process %d finished (PID: %d)\n",
             i + 1, getpid());

      exit(0);
    }
  }

  for(int i = 0; i < 3; i++){
    wait(0);
  }

  printf("All processes finished\n");

  exit(0);
}
