#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int pid;
  int ticks;
  int count;

  pid = getpid();
  ticks = uptime();
  pause(0);
  count = getsyscount();

  printf("getsyscount: pid=%d uptime=%d argc=%d\n", pid, ticks, argc - 1);
  printf("getsyscount() returned %d\n", count);

  exit(0);
}