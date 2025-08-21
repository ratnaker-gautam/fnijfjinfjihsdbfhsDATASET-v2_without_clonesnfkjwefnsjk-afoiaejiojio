//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

// Define the maximum number of arguments that can be passed to a command
#define MAX_ARGS 10

// Define the maximum length of a command line
#define MAX_LINE_LENGTH 1024

// Define the characters that are used to separate commands and arguments
#define DELIMITERS " \t\n"

// Define the prompt that is displayed to the user
#define PROMPT "myshell> "

// Main function
int main() {
  // Loop forever until the user enters "exit"
  while (1) {
    // Display the prompt
    printf(PROMPT);

    // Read a line of input from the user
    char line[MAX_LINE_LENGTH];
    fgets(line, MAX_LINE_LENGTH, stdin);

    // Remove the newline character from the end of the line
    line[strcspn(line, "\n")] = 0;

    // Check if the user entered "exit"
    if (strcmp(line, "exit") == 0) {
      // Exit the shell
      return 0;
    }

    // Tokenize the line into commands and arguments
    char *args[MAX_ARGS];
    char *token = strtok(line, DELIMITERS);
    int i = 0;
    while (token != NULL && i < MAX_ARGS) {
      args[i] = token;
      token = strtok(NULL, DELIMITERS);
      i++;
    }

    // Check if the command is valid
    if (args[0] == NULL) {
      // The command is invalid, so print an error message
      printf("Invalid command\n");
      continue;
    }

    // Fork a child process
    pid_t pid = fork();

    // If the child process is created successfully, execute the command
    if (pid == 0) {
      execvp(args[0], args);

      // If the execvp() call fails, print an error message and exit the child process
      perror("execvp");
      exit(1);
    }

    // Wait for the child process to complete
    int status;
    waitpid(pid, &status, 0);

    // Check if the child process exited normally
    if (WIFEXITED(status)) {
      // The child process exited normally, so print the exit status
      printf("Exit status: %d\n", WEXITSTATUS(status));
    } else {
      // The child process did not exit normally, so print an error message
      printf("Child process terminated abnormally\n");
    }
  }

  return 0;
}