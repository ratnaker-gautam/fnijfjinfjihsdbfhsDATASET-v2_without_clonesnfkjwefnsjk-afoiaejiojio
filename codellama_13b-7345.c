//Code Llama-13B DATASET v1.0 Category: System process viewer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define MAX_COMMAND_SIZE 256
#define MAX_ARGUMENTS 10

int main(int argc, char *argv[]) {
  int i, j, status;
  pid_t pid;
  char command[MAX_COMMAND_SIZE];
  char *arguments[MAX_ARGUMENTS];
  char *token;
  char *line = NULL;
  size_t len = 0;
  ssize_t read;

  // Read command from standard input
  while ((read = getline(&line, &len, stdin)) != -1) {
    // Tokenize the command and arguments
    token = strtok(line, " ");
    for (i = 0; token != NULL; i++) {
      arguments[i] = token;
      token = strtok(NULL, " ");
    }
    arguments[i] = NULL;

    // Fork a new process
    pid = fork();
    if (pid == 0) {
      // Child process
      execvp(arguments[0], arguments);
      printf("Command not found: %s\n", arguments[0]);
      exit(EXIT_FAILURE);
    } else if (pid < 0) {
      // Error forking
      printf("Error forking\n");
      exit(EXIT_FAILURE);
    } else {
      // Parent process
      waitpid(pid, &status, 0);
    }
  }

  // Clean up
  free(line);
  exit(EXIT_SUCCESS);
}