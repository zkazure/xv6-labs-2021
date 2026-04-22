#include "kernel/types.h"
#include "user/user.h"

void __attribute__((noreturn))
prime_sieve(int in)
{
  int p, n;
  n = read(in, &p, sizeof(p));
  if (n < 0) {
    printf("%d, read error\n", getpid());
    exit(1);
  } else if (n == 0) {
    close(in);
    exit(1);
  }

  printf("prime %d\n",  p);


  int fd[2];
  if(pipe(fd) < 0) {
    close(in);
    printf("%d: pipe error\n", getpid());
    exit(1);
  }

  int pid = fork();
  if (pid < 0) {
    close(in);
    close(fd[0]);
    close(fd[1]);
    printf("%d: fork error\n", getpid());
    exit(1);
  }

  if (pid == 0) {
    close(in);
    close(fd[1]);
    prime_sieve(fd[0]);
    exit(0);
  } else {
    close(fd[0]);
    int x;
    while (read(in, &x, sizeof(x)) > 0) {
      if (x % p == 0) continue;
      write(fd[1], &x, sizeof(x));
    }
    close(in);
    close(fd[1]);

    wait(0);
    exit(0);
  }
}

int
main()
{
  int fd[2];
  if(pipe(fd) < 0) {
    printf("%d: pipe error\n", getpid());
    exit(1);
  }

  int pid = fork();
  if (pid < 0) {
    close(fd[0]);
    close(fd[1]);
    printf("%d: fork error\n", getpid());
    exit(1);
  } else if (pid == 0) {
    close(fd[1]);
    prime_sieve(fd[0]);
    exit(0);
  } else {
    close(fd[0]);
    for (int i = 2; i <= 35; ++i) {
      write(fd[1], &i, sizeof(i));
    }
    close(fd[1]);
    wait(0);
    exit(0);
  }
  return 0;
}
