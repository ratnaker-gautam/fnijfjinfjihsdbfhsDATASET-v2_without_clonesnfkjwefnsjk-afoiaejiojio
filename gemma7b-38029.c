//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 1024

char shell_prompt[] = "sh$ ";

void execute_command(char **cmd) {
  char **args = NULL;
  int i = 0;

  // Tokenize the command line
  args = malloc(MAX_CMD_LEN * sizeof(char *));
  while (*cmd && **cmd != '\0') {
    args[i++] = strdup(*cmd);
    cmd++;
  }

  // Check if the command is valid
  if (args[0] == NULL) {
    printf("Error: invalid command.\n");
  } else if (strcmp(args[0], "exit") == 0) {
    exit(0);
  } else if (strcmp(args[0], "help") == 0) {
    print_help();
  } else {
    // Execute the command
    system(args[0]);
  }

  // Free the memory allocated for args
  free(args);
}

void print_help() {
  printf("Available commands:\n");
  printf("  exit: Exit the shell.\n");
  printf("  help: Display this help message.\n");
  printf("  <command name>: Execute a command.\n");
}

int main() {
  char cmd[MAX_CMD_LEN];

  // Display the shell prompt
  printf("%s", shell_prompt);

  // Get the command line input
  fgets(cmd, MAX_CMD_LEN, stdin);

  // Execute the command
  execute_command(&cmd);

  return 0;
}