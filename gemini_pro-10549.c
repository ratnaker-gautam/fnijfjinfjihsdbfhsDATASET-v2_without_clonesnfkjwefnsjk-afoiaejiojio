//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_ARGS 10
#define MAX_LINE_LENGTH 1024

void execute(char *argv[]) {
  pid_t pid = fork();
  if (pid == -1) {
    perror("fork");
    exit(EXIT_FAILURE);
  } else if (pid == 0) {
    execvp(argv[0], argv);
    perror("execvp");
    exit(EXIT_FAILURE);
  } else {
    int status;
    waitpid(pid, &status, 0);
  }
}

int main(int argc, char *argv[]) {
  char line[MAX_LINE_LENGTH];
  char *args[MAX_ARGS];
  int num_args;

  while (1) {
    printf("> ");
    fgets(line, MAX_LINE_LENGTH, stdin);

    num_args = 0;
    char *token = strtok(line, " ");
    while (token != NULL) {
      args[num_args++] = token;
      token = strtok(NULL, " ");
    }
    args[num_args] = NULL;

    if (num_args == 0) {
      continue;
    } else if (strcmp(args[0], "exit") == 0) {
      exit(EXIT_SUCCESS);
    } else {
      execute(args);
    }
  }

  return EXIT_SUCCESS;
}