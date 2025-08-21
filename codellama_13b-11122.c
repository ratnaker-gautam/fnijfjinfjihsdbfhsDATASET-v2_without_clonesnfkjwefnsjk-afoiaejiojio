//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 16

int main() {
  char command[MAX_COMMAND_LENGTH];
  char *args[MAX_ARGUMENTS];
  int num_args;
  int status;

  while (1) {
    printf("$ ");
    fgets(command, MAX_COMMAND_LENGTH, stdin);
    command[strcspn(command, "\n")] = 0; // Remove newline

    num_args = parse_args(command, args);
    if (num_args == 0) {
      continue;
    }

    status = run_command(args, num_args);
    if (status == -1) {
      printf("Unknown command: %s\n", args[0]);
    }
  }

  return 0;
}

int parse_args(char *command, char **args) {
  int num_args = 0;
  char *token;

  token = strtok(command, " ");
  while (token != NULL) {
    args[num_args++] = token;
    token = strtok(NULL, " ");
  }

  return num_args;
}

int run_command(char **args, int num_args) {
  if (num_args == 0) {
    return -1;
  }

  if (strcmp(args[0], "exit") == 0) {
    return 0;
  } else if (strcmp(args[0], "cd") == 0) {
    if (num_args != 2) {
      printf("Usage: cd <directory>\n");
      return -1;
    }
    return chdir(args[1]);
  } else if (strcmp(args[0], "ls") == 0) {
    if (num_args != 1) {
      printf("Usage: ls\n");
      return -1;
    }
    return system("ls");
  } else if (strcmp(args[0], "pwd") == 0) {
    if (num_args != 1) {
      printf("Usage: pwd\n");
      return -1;
    }
    return system("pwd");
  } else {
    return system(args[0]);
  }
}