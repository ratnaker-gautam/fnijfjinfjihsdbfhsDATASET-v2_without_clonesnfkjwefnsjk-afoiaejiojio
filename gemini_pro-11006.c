//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: Donald Knuth
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_ARGS 10
#define MAX_LINE_LENGTH 1024

/* A simple shell program. */
int main(int argc, char *argv[]) {
  char line[MAX_LINE_LENGTH];
  char *args[MAX_ARGS];
  int pid, status;

  while (1) {
    printf("knuthsh> ");
    fgets(line, MAX_LINE_LENGTH, stdin);

    // Parse the line into arguments.
    int num_args = 0;
    char *arg = strtok(line, " ");
    while (arg != NULL && num_args < MAX_ARGS) {
      args[num_args++] = arg;
      arg = strtok(NULL, " ");
    }

    // If there are no arguments, continue to the next line.
    if (num_args == 0) {
      continue;
    }

    // If the first argument is "exit", exit the shell.
    if (strcmp(args[0], "exit") == 0) {
      exit(0);
    }

    // Otherwise, fork a child process to execute the command.
    pid = fork();
    if (pid == 0) {
      // Child process.
      execvp(args[0], args);
      perror("execvp");
      exit(1);
    } else if (pid > 0) {
      // Parent process.
      waitpid(pid, &status, 0);
    } else {
      perror("fork");
    }
  }

  return 0;
}