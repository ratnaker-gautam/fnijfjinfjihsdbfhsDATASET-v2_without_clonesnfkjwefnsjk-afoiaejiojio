//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ARGS 10
#define MAX_LINE_LENGTH 100

// Prototype declarations
void parseArgs(char *line, char **args);
void executeCommand(char **args);

int main() {
  char line[MAX_LINE_LENGTH];
  char *args[MAX_ARGS];

  while (1) {
    printf("surprise-shell$ ");
    fflush(stdout);

    // Read a line from the user
    if (fgets(line, MAX_LINE_LENGTH, stdin) == NULL) {
      break;
    }

    // Parse the line into arguments
    parseArgs(line, args);

    // Execute the command
    executeCommand(args);
  }

  return 0;
}

void parseArgs(char *line, char **args) {
  char *token;

  // Get the first token (the command)
  token = strtok(line, " ");
  if (token != NULL) {
    args[0] = token;
  }

  // Get the remaining tokens (the arguments)
  int i = 1;
  while ((token = strtok(NULL, " ")) != NULL) {
    args[i] = token;
    i++;
  }

  // Null-terminate the array of arguments
  args[i] = NULL;
}

void executeCommand(char **args) {
  pid_t pid;

  // Fork a child process
  pid = fork();
  if (pid == 0) {
    // Child process
    execvp(args[0], args);

    // If execvp returns, it means the command was not found
    fprintf(stderr, "surprise-shell: command not found: %s\n", args[0]);
    exit(1);
  } else if (pid > 0) {
    // Parent process
    // Wait for the child process to finish
    waitpid(pid, NULL, 0);
  } else {
    // Fork failed
    fprintf(stderr, "surprise-shell: fork failed\n");
    exit(1);
  }
}