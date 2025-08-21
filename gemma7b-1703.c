//Gemma-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CMD_LEN 1024

int main() {
  char cmd[MAX_CMD_LEN];
  char *argv[MAX_CMD_LEN];
  int argc;

  while (1) {
    // Print prompt
    printf("$ ");

    // Get user input
    fgets(cmd, MAX_CMD_LEN, stdin);

    // Parse command line arguments
    argc = parse_cmd(cmd, argv);

    // Execute command
    if (argc > 0) {
      execvp(argv[0], argv);
    } else {
      printf("Error: Invalid command.\n");
    }
  }

  return 0;
}

int parse_cmd(char *cmd, char **argv) {
  char *p, *q;
  int argc = 0;

  // Remove trailing newline
  p = strchr(cmd, '\n');
  if (p) {
    *p = '\0';
  }

  // Split command into arguments
  argv[argc++] = strtok(cmd, " ");
  while ((q = strtok(NULL, " ")) != NULL) {
    argv[argc++] = q;
  }

  return argc;
}