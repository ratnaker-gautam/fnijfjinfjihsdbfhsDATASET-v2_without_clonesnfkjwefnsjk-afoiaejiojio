//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

// Maximum number of arguments
#define MAX_ARGS 10

// Maximum length of a command
#define MAX_COMMAND_LENGTH 100

// Main function
int main() {
  // Loop until the user enters "exit"
  while (1) {
    // Print the prompt
    printf("shell$ ");

    // Get the command from the user
    char command[MAX_COMMAND_LENGTH];
    fgets(command, MAX_COMMAND_LENGTH, stdin);

    // Check if the user entered "exit"
    if (strcmp(command, "exit\n") == 0) {
      break;
    }

    // Parse the command into arguments
    char *args[MAX_ARGS];
    char *arg = strtok(command, " ");
    int i = 0;
    while (arg != NULL) {
      args[i] = arg;
      i++;
      arg = strtok(NULL, " ");
    }
    args[i] = NULL;

    // Fork a child process
    pid_t pid = fork();

    // If the child process was successfully created
    if (pid == 0) {
      // Execute the command
      execvp(args[0], args);

      // If the execvp() call failed, print an error message and exit
      perror("execvp");
      exit(1);
    }

    // Wait for the child process to complete
    int status;
    waitpid(pid, &status, 0);

    // Check the exit status of the child process
    if (WIFEXITED(status)) {
      // If the child process exited normally, print the exit status
      printf("Exit status: %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
      // If the child process was terminated by a signal, print the signal number
      printf("Terminated by signal: %d\n", WTERMSIG(status));
    }
  }

  return 0;
}