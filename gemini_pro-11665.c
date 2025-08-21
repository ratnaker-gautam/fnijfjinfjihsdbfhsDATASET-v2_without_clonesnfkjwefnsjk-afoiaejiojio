//GEMINI-pro DATASET v1.0 Category: System administration ; Style: protected
/* System administration example program in a protected style */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char **argv)
{
  int status;
  pid_t pid;
  char *command;

  if (argc < 2) {
    fprintf(stderr, "Usage: %s command\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  command = argv[1];

  /* Fork a child process */
  pid = fork();
  if (pid == -1) {
    perror("fork");
    exit(EXIT_FAILURE);
  }

  /* In the child process */
  if (pid == 0) {
    /* Drop privileges */
    if (setgid(getegid()) == -1) {
      perror("setgid");
      exit(EXIT_FAILURE);
    }
    if (setuid(geteuid()) == -1) {
      perror("setuid");
      exit(EXIT_FAILURE);
    }

    /* Execute the command */
    execvp(command, argv + 1);
    perror("execvp");
    exit(EXIT_FAILURE);
  }

  /* In the parent process */
  if (waitpid(pid, &status, 0) == -1) {
    perror("waitpid");
    exit(EXIT_FAILURE);
  }

  if (WIFEXITED(status)) {
    printf("The command '%s' exited with status %d\n", command, WEXITSTATUS(status));
  } else if (WIFSIGNALED(status)) {
    printf("The command '%s' was terminated by signal %d\n", command, WTERMSIG(status));
  } else {
    printf("The command '%s' exited with an unknown status\n", command);
  }

  return EXIT_SUCCESS;
}