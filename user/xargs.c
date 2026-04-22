#include "kernel/param.h"
#include "user/user.h"

void
xargs(char *argv[])
{
  int pid = fork();
  if (pid < 0) {
    fprintf(2, "fork error\n");
    exit(1);
  }
  if (pid == 0) {
    exec(argv[0], argv);
    fprintf(2, "xargs: exec %s failed\n", argv[0]);
    exit(1);
  } else {
    wait(0);
  }
}

int
main(int argc, char *argv[])
{
  if (argc < 2) {
    fprintf(2, "xargs require at least ONE argument\n");
    exit(1);
  }

  int i;
  char *xargv[MAXARG];
  int base_argc = 0;
  for (i = 1; i < argc; ++i) {
    xargv[base_argc++] = argv[i];
  }
  /* for (int i = 0; i < base_argc; ++i) { */
  /*   printf("%s\n", xargv[i]); */
  /* } */

  char line[512];
  char *p = line;
  while(read(0, p, 1) == 1) {
    if (p >= line + sizeof(line) - 1) {
      fprintf(2, "xargs: arguments to long\n");
      exit(1);
    }
    if (*p == '\n') {
      *p = 0;
      // exec
      xargv[base_argc] = line;
      xargv[base_argc + 1] = 0;
      xargs(xargv);
      /* printf("%s\n", xargv[base_argc]); */
      /* printf("\n"); */
      p = line;
      continue;
    }

    p++;
  }
  if (p > line) {
    *p = 0;
    xargv[base_argc] = line;
    xargv[base_argc + 1] = 0;
    xargs(xargv);
  }

  exit(0);
}

// echo world | xargs echo hello
