//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: high level of detail
/*
 * Example of a simple Unix-like shell program in C
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE 80
#define MAX_ARGS 20

int main() {
  char line[MAX_LINE];
  char *args[MAX_ARGS];
  int num_args;
  char *command;
  char *arguments;
  int status;

  while (1) {
    printf("$ ");
    fgets(line, sizeof(line), stdin);
    command = strtok(line, " ");
    num_args = 0;
    while (command != NULL) {
      args[num_args++] = command;
      command = strtok(NULL, " ");
    }
    args[num_args] = NULL;

    if (num_args == 0) {
      continue;
    }

    pid_t pid = fork();
    if (pid == 0) {
      execvp(args[0], args);
      printf("Command not found\n");
      exit(1);
    } else if (pid < 0) {
      printf("Error forking\n");
      exit(1);
    } else {
      wait(&status);
    }
  }
  return 0;
}