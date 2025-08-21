//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: synchronous
// A simple C shell example program in a synchronous style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

// The maximum length of a command string
#define MAX_CMD_LEN 256

// The main function of the shell
int main(int argc, char *argv[]) {
  // Declare variables
  char cmd_str[MAX_CMD_LEN];
  char *cmd_argv[MAX_CMD_LEN];
  int cmd_argc;
  int cmd_status;

  // Loop indefinitely
  while (1) {
    // Display the shell prompt
    printf("$ ");

    // Read the command from the user
    fgets(cmd_str, MAX_CMD_LEN, stdin);

    // Tokenize the command string
    cmd_argc = 0;
    cmd_argv[cmd_argc] = strtok(cmd_str, " ");
    while (cmd_argv[cmd_argc] != NULL) {
      cmd_argc++;
      cmd_argv[cmd_argc] = strtok(NULL, " ");
    }

    // Execute the command
    switch (fork()) {
      case -1:
        // Error forking the process
        perror("fork");
        break;
      case 0:
        // Child process
        execvp(cmd_argv[0], cmd_argv);
        perror("execvp");
        exit(1);
      default:
        // Parent process
        wait(&cmd_status);
        break;
    }
  }

  return 0;
}