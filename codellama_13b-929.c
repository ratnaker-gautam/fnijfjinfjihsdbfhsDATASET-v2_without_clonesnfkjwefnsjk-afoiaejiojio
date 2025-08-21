//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_LINE_LENGTH 80
#define MAX_ARGUMENTS 10

int main(int argc, char **argv) {
  char line[MAX_LINE_LENGTH];
  char *arguments[MAX_ARGUMENTS];
  int argument_count;
  pid_t child_pid;
  int child_status;

  while (1) {
    printf("myshell> ");
    fgets(line, MAX_LINE_LENGTH, stdin);
    line[strcspn(line, "\n")] = 0; // remove newline character

    argument_count = parse_arguments(line, arguments);
    if (argument_count == 0) {
      continue;
    }

    if (strcmp(arguments[0], "exit") == 0) {
      break;
    }

    child_pid = fork();
    if (child_pid == 0) {
      // Child process
      if (execvp(arguments[0], arguments) == -1) {
        printf("myshell: %s: command not found\n", arguments[0]);
        exit(1);
      }
    } else {
      // Parent process
      waitpid(child_pid, &child_status, 0);
    }
  }

  return 0;
}

int parse_arguments(char *line, char **arguments) {
  char *token = strtok(line, " ");
  int argument_count = 0;

  while (token != NULL) {
    arguments[argument_count++] = token;
    token = strtok(NULL, " ");
  }

  return argument_count;
}