//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_ARGS 10
#define MAX_LINE_LENGTH 1024

void parse_line(char *line, char **args) {
  int i = 0;
  char *token;

  token = strtok(line, " ");
  while (token != NULL) {
    args[i] = strdup(token);
    i++;
    token = strtok(NULL, " ");
  }

  args[i] = NULL;
}

int execute_command(char **args) {
  pid_t pid;
  int status;

  pid = fork();
  if (pid == -1) {
    perror("fork");
    return -1;
  } else if (pid == 0) {
    execvp(args[0], args);
    perror("execvp");
    exit(1);
  } else {
    waitpid(pid, &status, 0);
    if (WIFEXITED(status)) {
      return WEXITSTATUS(status);
    } else {
      return -1;
    }
  }
}

void main_loop() {
  char line[MAX_LINE_LENGTH];
  char *args[MAX_ARGS];
  int status;

  while (1) {
    printf("shell> ");
    fflush(stdout);

    if (fgets(line, MAX_LINE_LENGTH, stdin) == NULL) {
      break;
    }

    parse_line(line, args);

    if (strcmp(args[0], "exit") == 0) {
      break;
    }

    status = execute_command(args);
    if (status == -1) {
      perror("execute_command");
    }
  }
}

int main() {
  main_loop();

  return 0;
}