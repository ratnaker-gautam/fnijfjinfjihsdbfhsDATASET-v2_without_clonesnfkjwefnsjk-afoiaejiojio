//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: optimized
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_ARGS 10
#define MAX_LINE_LEN 1024

int main(int argc, char *argv[]) {
  char line[MAX_LINE_LEN];
  char *args[MAX_ARGS];

  while (1) {
    printf("mini-shell> ");
    fflush(stdout);

    if (fgets(line, MAX_LINE_LEN, stdin) == NULL) {
      printf("\n");
      break;
    }

    // Parse the line into arguments
    int num_args = 0;
    char *token = strtok(line, " ");
    while (token != NULL && num_args < MAX_ARGS) {
      args[num_args++] = token;
      token = strtok(NULL, " ");
    }
    args[num_args] = NULL;  // Terminate the array of arguments

    // If the first argument is empty, do nothing
    if (args[0] == NULL || *args[0] == '\0') {
      continue;
    }

    // Check if the command is built-in
    int is_builtin = strcmp(args[0], "cd") == 0 || strcmp(args[0], "exit") == 0;

    // Fork a child process to execute the command
    pid_t child_pid = fork();
    if (child_pid == 0) {
      // Child process: execute the command
      if (is_builtin) {
        if (strcmp(args[0], "cd") == 0) {
          chdir(args[1]);
        } else if (strcmp(args[0], "exit") == 0) {
          exit(0);
        }
      } else {
        execvp(args[0], args);
        perror("execvp");
        exit(1);
      }
    } else if (child_pid > 0) {
      // Parent process: wait for the child process to finish
      int status;
      waitpid(child_pid, &status, 0);
    } else {
      perror("fork");
    }
  }

  return 0;
}