//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

// Maximum number of arguments in a command
#define MAX_ARGS 10

// Maximum length of a command
#define MAX_COMMAND_LENGTH 100

// Structure representing a command
typedef struct command {
  char *argv[MAX_ARGS];
  int argc;
} command_t;

// Function to parse a command line into a command structure
command_t *parse_command(char *line) {
  command_t *cmd = malloc(sizeof(command_t));
  if (cmd == NULL) {
    return NULL;
  }

  // Initialize the command structure
  cmd->argc = 0;
  for (int i = 0; i < MAX_ARGS; i++) {
    cmd->argv[i] = NULL;
  }

  // Parse the command line into arguments
  char *token = strtok(line, " ");
  while (token != NULL) {
    if (cmd->argc < MAX_ARGS) {
      cmd->argv[cmd->argc++] = strdup(token);
    }
    token = strtok(NULL, " ");
  }

  return cmd;
}

// Function to execute a command
int execute_command(command_t *cmd) {
  // Fork a child process
  pid_t pid = fork();
  if (pid == -1) {
    return -1;
  }

  // Child process
  if (pid == 0) {
    // Execute the command
    execvp(cmd->argv[0], cmd->argv);

    // If execvp fails, print an error message and exit
    perror("execvp");
    exit(EXIT_FAILURE);
  }

  // Parent process
  else {
    // Wait for the child process to finish
    int status;
    waitpid(pid, &status, 0);

    // Return the exit status of the child process
    return WEXITSTATUS(status);
  }
}

// Main function
int main() {
  // Read a line from the user
  char line[MAX_COMMAND_LENGTH];
  printf("> ");
  fgets(line, MAX_COMMAND_LENGTH, stdin);

  // Parse the line into a command structure
  command_t *cmd = parse_command(line);
  if (cmd == NULL) {
    return -1;
  }

  // Execute the command
  int status = execute_command(cmd);

  // Free the memory allocated for the command structure
  for (int i = 0; i < cmd->argc; i++) {
    free(cmd->argv[i]);
  }
  free(cmd);

  // Return the exit status of the shell
  return status;
}