//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: genius
/*
 *  A unique C Basic Unix-like Shell example program in a genius style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_ARGUMENTS 10
#define MAX_COMMAND_LENGTH 100

int main(int argc, char **argv) {
  char command[MAX_COMMAND_LENGTH];
  char *arguments[MAX_ARGUMENTS];
  int status;

  while (1) {
    printf("$ ");
    fgets(command, MAX_COMMAND_LENGTH, stdin);

    // Remove newline character
    command[strcspn(command, "\n")] = 0;

    // Parse command and arguments
    char *token = strtok(command, " ");
    int argc = 0;
    while (token != NULL) {
      arguments[argc++] = token;
      token = strtok(NULL, " ");
    }

    // Handle command
    switch (fork()) {
      case 0:
        // Child process
        execvp(arguments[0], arguments);
        printf("Command not found: %s\n", arguments[0]);
        exit(1);
      case -1:
        // Error
        perror("fork");
        exit(1);
      default:
        // Parent process
        wait(&status);
        break;
    }
  }

  return 0;
}