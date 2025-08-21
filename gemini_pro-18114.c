//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/types.h>

// Function to execute a command
int execute(char *command) {
  char *args[10]; // Maximum of 10 arguments
  int num_args = 0; // Number of arguments

  // Tokenize the command into arguments
  char *token = strtok(command, " ");
  while (token != NULL) {
    args[num_args++] = token;
    token = strtok(NULL, " ");
  }

  // Execute the command
  pid_t pid = fork();
  if (pid == 0) {
    // Child process
    execvp(args[0], args);
    fprintf(stderr, "Error: Failed to execute command.\n");
    exit(1);
  } else if (pid > 0) {
    // Parent process
    int status;
    waitpid(pid, &status, 0);
    return WEXITSTATUS(status);
  } else {
    // Error
    fprintf(stderr, "Error: Failed to fork process.\n");
    return 1;
  }
}

// Main function
int main() {
  // Read input from the user
  char input[1024];
  printf("> ");
  fgets(input, sizeof(input), stdin);

  // Execute the command
  int status = execute(input);

  // Print the exit status
  printf("Exit status: %d\n", status);

  return 0;
}