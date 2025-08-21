//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: Alan Turing
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARGS 10
#define MAX_LINE_LENGTH 100

void parse_args(char *line, char *args[]) {
  int i = 0;
  char *token = strtok(line, " ");
  while (token != NULL && i < MAX_ARGS) {
    args[i++] = token;
    token = strtok(NULL, " ");
  }
  args[i] = NULL;
}

int main() {
  char line[MAX_LINE_LENGTH];
  char *args[MAX_ARGS];

  while (1) {
    printf("turing$ ");
    if (fgets(line, MAX_LINE_LENGTH, stdin) == NULL) {
      break;
    }
    parse_args(line, args);

    if (strcmp(args[0], "exit") == 0) {
      break;
    } else if (strcmp(args[0], "cd") == 0) {
      if (chdir(args[1]) != 0) {
        perror("chdir");
      }
    } else {
      int pid = fork();
      if (pid == 0) {
        execvp(args[0], args);
        perror("execvp");
        exit(1);
      } else if (pid > 0) {
        wait(NULL);
      } else {
        perror("fork");
      }
    }
  }
  return 0;
}