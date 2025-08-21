//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_ARGS 10

int main() {
  char *args[MAX_ARGS];
  char *line = NULL;
  size_t len = 0;
  ssize_t read;
  int status;

  while (1) {
    printf("> ");
    read = getline(&line, &len, stdin);
    if (read == -1) {
      perror("getline");
      exit(1);
    }

    // Parse the input line into arguments.
    int argc = 0;
    char *token = strtok(line, " ");
    while (token != NULL && argc < MAX_ARGS) {
      args[argc++] = token;
      token = strtok(NULL, " ");
    }

    // If the input line is empty, continue to the next line.
    if (argc == 0) {
      continue;
    }

    // If the first argument is "exit", exit the shell.
    if (strcmp(args[0], "exit") == 0) {
      exit(0);
    }

    // Fork a child process to execute the command.
    pid_t pid = fork();
    if (pid == -1) {
      perror("fork");
      exit(1);
    }

    // In the child process, execute the command.
    if (pid == 0) {
      execvp(args[0], args);
      perror("execvp");
      exit(1);
    }

    // In the parent process, wait for the child process to complete.
    waitpid(pid, &status, 0);

    // If the child process exited with an error, print an error message.
    if (WIFEXITED(status) && WEXITSTATUS(status) != 0) {
      fprintf(stderr, "%s: %s\n", args[0], strerror(WEXITSTATUS(status)));
    }
  }

  return 0;
}