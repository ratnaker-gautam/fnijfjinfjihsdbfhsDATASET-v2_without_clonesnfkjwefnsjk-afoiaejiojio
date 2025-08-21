//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

// Define the maximum length of a command
#define MAX_CMD_LEN 1024

// Define the maximum number of arguments in a command
#define MAX_ARGS 10

// Declare the main function
int main() {
  // Declare the variables
  char* cmd[MAX_ARGS];
  char buf[MAX_CMD_LEN];
  pid_t pid;
  int status;

  // Read the command from the user
  printf("Enter a command: ");
  fgets(buf, MAX_CMD_LEN, stdin);

  // Parse the command into arguments
  int num_args = 0;
  char* p = strtok(buf, " ");
  while (p != NULL && num_args < MAX_ARGS) {
    cmd[num_args++] = p;
    p = strtok(NULL, " ");
  }

  // Check if the command is valid
  if (num_args == 0) {
    printf("Invalid command\n");
    return 1;
  }

  // Fork a child process
  pid = fork();
  if (pid < 0) {
    perror("fork");
    return 1;
  }

  // Execute the command in the child process
  if (pid == 0) {
    execvp(cmd[0], cmd);
    perror("execvp");
    exit(1);
  }

  // Wait for the child process to finish
  waitpid(pid, &status, 0);

  // Print the exit status of the child process
  printf("Exit status: %d\n", status);

  // Return 0 to indicate success
  return 0;
}