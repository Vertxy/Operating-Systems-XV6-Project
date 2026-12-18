#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void
fail(char *message)
{
  fprintf(2, "FAIL: %s\n", message);
  exit(1);
}

void
work(int ticks)
{
  int start = uptime();

  while (uptime() - start < ticks) {
    for (volatile int i = 0; i < 10000; i++) {
      // Simulate CPU-bound work.
    }
  }
}

void
record(int fd, char event)
{
  if (write(fd, &event, 1) != 1)
    fail("Cannot record event");
}

void
run_test(int preemption)
{
  int events[2];
  int gate[2];
  int priorities[] = {20, 5, 10};
  int count = preemption ? 2 : 3;

  if (pipe(events) < 0 || pipe(gate) < 0)
    fail("Pipe creation failed");

  for (int i = 0; i < count; i++) {
    int pid = fork();

    if (pid < 0)
      fail("Fork failed");

    if (pid == 0) {
      char token;

      close(events[0]);
      close(gate[1]);

      // Wait until all priorities have been assigned.
      if (read(gate[0], &token, 1) != 1)
        fail("Gate failed");

      close(gate[0]);

      if (!preemption) {
        record(events[1], 'A' + i);
        work(3);
        record(events[1], 'a' + i);
      } else if (i == 0) {
        record(events[1], 'H');

        // Higher-priority process sleeps.
        pause(5);

        // Higher-priority process wakes up.
        record(events[1], 'W');
      } else {
        record(events[1], 'L');

        // Lower-priority process performs CPU work.
        work(25);

        record(events[1], 'F');
      }

      close(events[1]);
      exit(0);
    }

    int priority;

    if (preemption)
      priority = (i == 0) ? 1 : 20;
    else
      priority = priorities[i];

    if (setpriority(pid, priority) != 0)
      fail("Cannot set child priority");

    if (getpriority(pid) != priority)
      fail("Incorrect child priority");
  }

    char tokens[3] = {'x', 'x', 'x'};

  if (write(gate[1], tokens, count) != count)
    fail("Cannot release children");

  close(gate[0]);
  close(gate[1]);
  close(events[1]);

  for (int i = 0; i < count; i++) {
    int status;

    if (wait(&status) < 0 || status != 0)
      fail("Child process failed");
  }

  char result[16];
  int n = 0;
  int r;

  while ((r = read(events[0], result + n, 1)) > 0) {
    n++;

    if (n >= sizeof(result) - 1)
      fail("Too many events");
  }

  if (r < 0)
    fail("Cannot read events");

  result[n] = '\0';
  close(events[0]);

  char *expected = preemption ? "HLWF" : "BbCcAa";

  printf("Actual:   %s\n", result);
  printf("Expected: %s\n", expected);

  if (strcmp(result, expected) != 0)
    fail("Unexpected scheduling order");

  printf("PASS\n");
}

int
main(void)
{
  int pid = getpid();

  printf("=== Priority system call test ===\n");

  printf("Default priority: %d\n", getpriority(pid));

  if (getpriority(pid) != 16)
    fail("Incorrect default priority");

  if (setpriority(pid, -1) != -1)
    fail("Accepted invalid priority");

  if (setpriority(pid, 32) != -1)
    fail("Accepted invalid priority");

  if (getpriority(-1) != -1)
    fail("Accepted invalid PID");

  if (setpriority(pid, 0) != 0 ||
      getpriority(pid) != 0)
    fail("Cannot change priority");

  printf("New priority: %d\n", getpriority(pid));
  printf("PASS\n");

  printf("\n=== Priority execution order test ===\n");
  run_test(0);

  printf("\n=== Preemption test ===\n");
  run_test(1);

  printf("\nAll priority tests passed!\n");

  exit(0);
}
