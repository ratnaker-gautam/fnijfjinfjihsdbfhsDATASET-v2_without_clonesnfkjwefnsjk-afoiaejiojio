//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

// Macros

#define MAX_ARGS 10
#define MAX_LINE 256

// Function prototypes

int parse_line(char *line, char *args[]);
void execute_command(char *args[]);

// Main function

int main() {
  char line[MAX_LINE];  // Input line
  char *args[MAX_ARGS]; // Array of arguments

  while (1) {
    // Print the prompt
    printf("\nmyshell> ");

    // Read the input line
    if (!fgets(line, MAX_LINE, stdin)) {
      printf("\n");
      exit(0);
    }

    // Parse the input line into arguments
    if (parse_line(line, args) == -1) {
      printf("Error parsing line\n");
      continue;
    }

    // Execute the command
    execute_command(args);
  }

  return 0;
}

// Parse the input line into arguments

int parse_line(char *line, char *args[]) {
  int i = 0;
  char *token;

  // Split the line into tokens
  token = strtok(line, " \t\n");
  while (token != NULL) {
    args[i++] = token;
    token = strtok(NULL, " \t\n");
  }

  // Null-terminate the array of arguments
  args[i] = NULL;

  // Check for empty line
  if (i == 0) {
    return -1;
  }

  return 0;
}

// Execute the command

void execute_command(char *args[]) {
  int pid;  // Process ID
  int status;  // Status of the child process

  // Fork a child process
  pid = fork();

  if (pid == -1) {
    printf("Error forking child process\n");
    return;
  }

  // Child process
  if (pid == 0) {
    // Execute the command
    if (execvp(args[0], args) == -1) {
      printf("Error executing command\n");
      exit(1);
    }
  }

  // Parent process
  else {
    // Wait for the child process to complete
    wait(&status);

    // Check the status of the child process
    if (WIFEXITED(status)) {
      printf("Child process exited with status %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
      printf("Child process terminated by signal %d\n", WTERMSIG(status));
    }
  }
}