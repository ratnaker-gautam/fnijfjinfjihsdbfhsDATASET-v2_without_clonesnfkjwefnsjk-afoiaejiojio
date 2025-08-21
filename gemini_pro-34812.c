//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_ARGS 10
#define MAX_LINE_SIZE 1024

int main() {
  char line[MAX_LINE_SIZE];
  char *args[MAX_ARGS];
  int num_args;

  while (1) {
    printf("matrix-> ");
    fflush(stdout);

    if (fgets(line, MAX_LINE_SIZE, stdin) == NULL) {
      break;
    }

    num_args = parse_args(line, args);

    if (num_args == 0) {
      continue;
    }

    if (strcmp(args[0], "exit") == 0) {
      break;
    }

    pid_t pid = fork();

    if (pid == 0) {
      execvp(args[0], args);
      perror("execvp");
      exit(1);
    } else {
      waitpid(pid, NULL, 0);
    }
  }

  return 0;
}

int parse_args(char *line, char **args) {
  int num_args = 0;

  char *token = strtok(line, " ");

  while (token != NULL && num_args < MAX_ARGS) {
    args[num_args++] = token;
    token = strtok(NULL, " ");
  }

  return num_args;
}