//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

// Romeo and Juliet C Shell

// Constants
#define MAX_LINE_LENGTH 1024
#define MAX_ARGS 64

// Data types
typedef struct {
  char *args[MAX_ARGS];
  int num_args;
} command_t;

// Function declarations
int get_line(char *line);
command_t parse_line(char *line);
int execute_command(command_t command);
void run_shell();

// Main function
int main() {
  run_shell();
  return 0;
}

// Get a line of input from the user
int get_line(char *line) {
  printf("> ");
  return fgets(line, MAX_LINE_LENGTH, stdin) != NULL;
}

// Parse a line of input into a command struct
command_t parse_line(char *line) {
  command_t command;
  command.num_args = 0;

  // Tokenize the line
  char *token = strtok(line, " ");
  while (token != NULL) {
    command.args[command.num_args++] = token;
    token = strtok(NULL, " ");
  }

  // Null-terminate the args array
  command.args[command.num_args] = NULL;

  return command;
}

// Execute a command
int execute_command(command_t command) {
  // Fork a new process
  pid_t pid = fork();
  if (pid == 0) {
    // Child process
    execvp(command.args[0], command.args);
    perror("execvp");
    exit(1);
  } else if (pid > 0) {
    // Parent process
    int status;
    waitpid(pid, &status, 0);
    return status;
  } else {
    // Fork failed
    perror("fork");
    return -1;
  }
}

// Run the shell
void run_shell() {
  while (1) {
    // Get a line of input
    char line[MAX_LINE_LENGTH];
    if (!get_line(line)) {
      break;
    }

    // Parse the line
    command_t command = parse_line(line);

    // Execute the command
    execute_command(command);
  }
}