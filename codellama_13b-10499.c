//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: lively
/*
 * A lively C Basic Unix-like Shell example program.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE_LENGTH 256
#define MAX_ARGUMENTS 10

int main() {
  char* arguments[MAX_ARGUMENTS];
  char line[MAX_LINE_LENGTH];

  while (1) {
    printf("$ ");
    fgets(line, MAX_LINE_LENGTH, stdin);

    // Tokenize the input line
    char* token = strtok(line, " ");
    int i = 0;
    while (token != NULL && i < MAX_ARGUMENTS) {
      arguments[i++] = token;
      token = strtok(NULL, " ");
    }
    arguments[i] = NULL;

    // Check if the input line is empty or contains only whitespace
    if (line[0] == '\n' || line[0] == '\0') {
      continue;
    }

    // Execute the command
    if (arguments[0] != NULL) {
      if (strcmp(arguments[0], "cd") == 0) {
        // Change the current working directory
        if (arguments[1] != NULL) {
          if (chdir(arguments[1]) != 0) {
            printf("Error: cannot change directory\n");
          }
        } else {
          printf("Usage: cd <directory>\n");
        }
      } else if (strcmp(arguments[0], "echo") == 0) {
        // Echo the arguments
        for (int i = 1; i < MAX_ARGUMENTS; i++) {
          if (arguments[i] != NULL) {
            printf("%s ", arguments[i]);
          }
        }
        printf("\n");
      } else {
        // Execute the command using fork and exec
        pid_t pid = fork();
        if (pid == 0) {
          // Child process
          if (execvp(arguments[0], arguments) == -1) {
            printf("Error: cannot execute command\n");
          }
        } else if (pid > 0) {
          // Parent process
          wait(NULL);
        } else {
          printf("Error: cannot fork process\n");
        }
      }
    }
  }

  return 0;
}