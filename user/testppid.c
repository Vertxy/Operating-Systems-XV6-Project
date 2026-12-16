#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int pid;

  printf("Parent PID: %d\n", getpid());

  pid = fork();

  if (pid < 0) {
    printf("Fork failed\n");
    exit(1);
  }

  if (pid == 0) {
    printf("Child PID: %d\n", getpid());
    printf("Child's PPID: %d\n", getppid());
    exit(0);
  }

  wait(0);
  exit(0);
}
