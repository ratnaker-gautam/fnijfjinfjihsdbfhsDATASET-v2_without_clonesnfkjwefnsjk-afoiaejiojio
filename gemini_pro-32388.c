//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_ARGS 10
#define MAX_LINE_LENGTH 1024

void print_prompt() {
  printf("adashell> ");
}

int main() {
  char line[MAX_LINE_LENGTH];
  char *args[MAX_ARGS];
  int num_args;
  int status;

  while (1) {
    print_prompt();
    fgets(line, MAX_LINE_LENGTH, stdin);
    num_args = parse_args(line, args);

    if (num_args == 0) {
      continue;
    } else if (strcmp(args[0], "exit") == 0) {
      break;
    } else {
      pid_t pid = fork();

      if (pid == 0) {
        execvp(args[0], args);
        perror("execvp");
        exit(EXIT_FAILURE);
      } else {
        wait(&status);
      }
    }
  }

  return 0;
}

int parse_args(char *line, char **args) {
  int num_args = 0;
  char *token;

  token = strtok(line, " ");
  while (token != NULL && num_args < MAX_ARGS) {
    args[num_args++] = token;
    token = strtok(NULL, " ");
  }

  return num_args;
}