//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_ARGS 10
#define MAX_LINE_LENGTH 1024

void parse_line(char *line, char *args[]) {
  int i = 0;
  char *p = strtok(line, " ");
  while (p != NULL && i < MAX_ARGS) {
    args[i++] = p;
    p = strtok(NULL, " ");
  }
  args[i] = NULL;
}

void execute_command(char *args[]) {
  pid_t pid = fork();
  if (pid == 0) {
    execvp(args[0], args);
    fprintf(stderr, "Error executing command: %s\n", args[0]);
    exit(EXIT_FAILURE);
  } else {
    int status;
    waitpid(pid, &status, 0);
  }
}

int main() {
  char line[MAX_LINE_LENGTH];
  char *args[MAX_ARGS];

  while (1) {
    printf("genesis-shell> ");
    if (fgets(line, MAX_LINE_LENGTH, stdin) == NULL) {
      printf("\n");
      break;
    }

    parse_line(line, args);

    if (strcmp(args[0], "exit") == 0) {
      break;
    } else if (strcmp(args[0], "cd") == 0) {
      if (chdir(args[1]) < 0) {
        fprintf(stderr, "Error changing directory: %s\n", args[1]);
      }
    } else {
      execute_command(args);
    }
  }

  return 0;
}