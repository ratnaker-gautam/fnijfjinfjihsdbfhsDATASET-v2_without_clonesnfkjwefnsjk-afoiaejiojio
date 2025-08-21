//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 64

// Global variables
char *name = "root"; // Current user name
char *shell = "/bin/bash"; // Current shell

// Function to execute a command and print the output
void execute_cmd(char *cmd) {
  int status;
  pid_t pid = fork();

  if (pid == 0) { // Child process
    // Redirect standard input, output, and error to /dev/null
    dup2(0, 1); dup2(0, 2);
    // Execute the command
    execvp(cmd, cmd);
    // Should never reach here, but just in case...
    perror("execute_cmd");
    exit(1);
  } else { // Parent process
    wait(&status);
    // Print the command and its output
    printf("User %s ran command: %s\n", name, cmd);
    if (WIFEXITED(status)) {
      printf("Command exit status: %d\n", WEXITSTATUS(status));
    } else {
      printf("Command did not exit successfully\n");
    }
  }
}

int main() {
  // Set the current user name and shell
  name = getlogin();
  shell = getenv("SHELL");

  // Print a welcoming message
  printf("Welcome, %s! You are running %s shell\n", name, shell);

  // Get the user's input and execute it
  char cmd[MAX_CMD_LEN];
  printf("Enter a command: ");
  fgets(cmd, MAX_CMD_LEN, stdin);
  execute_cmd(cmd);

  // Clean up and exit
  printf("Goodbye, %s! Remember, with great power comes great responsibility\n", name);
  return 0;
}