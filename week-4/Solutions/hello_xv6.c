#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  printf("Hello, xv6! This is %s.\n", "Ankush");
  printf("Number of arguments: %d\n", argc - 1);

  for (int i = 1; i < argc; i++) {
    printf("arg %d: %s\n", i, argv[i]);
  }

  printf("xv6 knows %d system calls.\n", 22);
  exit(0);
}