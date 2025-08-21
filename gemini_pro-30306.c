//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <errno.h>

#define MAX_LINE 256
#define MAX_ARGS 64

int main(void) {
  char line[MAX_LINE];
  char *args[MAX_ARGS];
  int num_args;
  pid_t pid;
  int status;

  while (1) {
    printf("osh> ");
    if (fgets(line, MAX_LINE, stdin) == NULL) {
      break;
    }

    num_args = parse_args(line, args);
    if (num_args == 0) {
      continue;
    }

    if (strcmp(args[0], "exit") == 0) {
      break;
    }

    pid = fork();
    if (pid < 0) {
      perror("fork failed");
      continue;
    }

    if (pid == 0) {
      execvp(args[0], args);
      perror("execvp failed");
      exit(1);
    }

    while (wait(&status) != pid);
    if (WIFEXITED(status)) {
      printf("Process exited with status %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
      printf("Process killed by signal %d\n", WTERMSIG(status));
    }
  }

  return 0;
}

int parse_args(char *line, char **args) {
  int num_args = 0;
  char *token = strtok(line, " ");
  while (token != NULL) {
    args[num_args] = token;
    num_args++;
    token = strtok(NULL, " ");
  }
  args[num_args] = NULL;
  return num_args;
}