//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// Built-in commands
#define EXIT "exit"
#define CD   "cd"

// Max command length
#define MAX_CMD_LEN 1024

// Max number of arguments
#define MAX_ARGS 32

// Prompt
#define PROMPT "$ "

// Function to split the command into arguments
void split_args(char *cmd, char **args) {
  char *arg;
  int i = 0;

  arg = strtok(cmd, " ");
  while (arg != NULL) {
    args[i] = arg;
    i++;
    arg = strtok(NULL, " ");
  }

  args[i] = NULL;
}

// Function to execute the command
int execute_cmd(char **args) {
  pid_t pid;
  int status;

  // Fork a new process
  pid = fork();
  if (pid < 0) {
    perror("Fork failed");
    return -1;
  } else if (pid == 0) {
    // Child process
    if (execvp(args[0], args) < 0) {
      perror("Execvp failed");
      exit(1);
    }
  } else {
    // Parent process
    waitpid(pid, &status, 0);
    if (WIFEXITED(status)) {
      return WEXITSTATUS(status);
    } else {
      return -1;
    }
  }

  return 0;
}

// Function to handle built-in commands
int handle_builtin(char **args) {
  if (strcmp(args[0], EXIT) == 0) {
    exit(0);
  } else if (strcmp(args[0], CD) == 0) {
    if (chdir(args[1]) < 0) {
      perror("Chdir failed");
      return -1;
    }
  }

  return 0;
}

// Main function
int main() {
  char cmd[MAX_CMD_LEN];
  char *args[MAX_ARGS];

  while (1) {
    // Print the prompt
    printf(PROMPT);

    // Get the command from the user
    if (fgets(cmd, MAX_CMD_LEN, stdin) == NULL) {
      perror("Fgets failed");
      return -1;
    }

    // Split the command into arguments
    split_args(cmd, args);

    // Handle built-in commands
    if (handle_builtin(args) < 0) {
      return -1;
    }

    // Execute the command
    if (execute_cmd(args) < 0) {
      return -1;
    }
  }

  return 0;
}