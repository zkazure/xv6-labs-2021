#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int second;

  if (argc != 2) {
    printf("Usage: %s [NUMBER]\n", argv[0]);
    exit(1);
  }

  second = atoi(argv[1]);
  printf("(nothing happens for a little while)\n");
  sleep(second);

  exit(0);
}
