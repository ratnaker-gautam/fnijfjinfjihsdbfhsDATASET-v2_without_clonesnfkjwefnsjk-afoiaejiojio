//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Function to print a cheerful greeting
void greet() {
  printf("*****************************************\n");
  printf("* Welcome to the most cheerful shell ever! *\n");
  printf("*****************************************\n");
}

// Function to execute a command
void execute(char *command) {
  // Fork a new process
  pid_t pid = fork();

  if (pid == -1) {
    // Fork failed
    perror("fork");
    exit(EXIT_FAILURE);
  } else if (pid == 0) {
    // Child process
    execlp("/bin/sh", "sh", "-c", command, NULL);
    perror("execlp");
    exit(EXIT_FAILURE);
  } else {
    // Parent process
    int status;
    waitpid(pid, &status, 0);
  }
}

// Function to read a line from the terminal
char *readline() {
  char *line = NULL;
  size_t len = 0;
  getline(&line, &len, stdin);
  return line;
}

// Main function
int main() {
  // Greet the user
  greet();

  // Read a line from the terminal
  char *line = readline();

  // Execute the command
  execute(line);

  // Free the memory allocated for the line
  free(line);

  return EXIT_SUCCESS;
}