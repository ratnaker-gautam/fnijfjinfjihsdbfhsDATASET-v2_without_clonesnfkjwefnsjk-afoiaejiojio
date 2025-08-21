//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_LINE_LENGTH 1024
#define MAX_ARGS 128

void parse_line(char *line, char **args) {
  int i = 0;
  char *arg = strtok(line, " ");
  while (arg != NULL) {
    args[i++] = arg;
    arg = strtok(NULL, " ");
  }
  args[i] = NULL;
}

int execute_command(char **args) {
  pid_t pid = fork();
  if (pid == 0) {
    execvp(args[0], args);
    exit(1);
  } else {
    int status;
    waitpid(pid, &status, 0);
    return status;
  }
}

void interactive_shell() {
  char line[MAX_LINE_LENGTH];
  char *args[MAX_ARGS];

  while (1) {
    printf("> ");
    fgets(line, MAX_LINE_LENGTH, stdin);
    if (strcmp(line, "exit\n") == 0) {
      break;
    }

    parse_line(line, args);
    execute_command(args);
  }
}

int main() {
  interactive_shell();
  return 0;
}