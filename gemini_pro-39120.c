//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_LINE_LEN 1024
#define MAX_ARGS 64

void parse_line(char *line, char **args) {
  int i = 0;
  char *token;

  token = strtok(line, " \t\n");
  while (token != NULL) {
    args[i++] = token;
    token = strtok(NULL, " \t\n");
  }
  args[i] = NULL;
}

int execute_command(char **args) {
  int status;
  pid_t pid;

  if ((pid = fork()) == -1) {
    perror("fork failed");
    return -1;
  } else if (pid == 0) {
    // Child process
    if (execvp(args[0], args) == -1) {
      perror("execvp failed");
      exit(EXIT_FAILURE);
    }
  } else {
    // Parent process
    wait(&status);
    return status;
  }
}

int main() {
  char line[MAX_LINE_LEN];
  char *args[MAX_ARGS];
  int status;

  while (1) {
    printf("> ");
    fflush(stdout);

    fgets(line, MAX_LINE_LEN, stdin);
    if (strcmp(line, "exit\n") == 0) {
      exit(EXIT_SUCCESS);
    }

    parse_line(line, args);
    status = execute_command(args);

    if (status == -1) {
      printf("Command failed\n");
    } else if (WIFEXITED(status)) {
      printf("Command exited with status %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
      printf("Command terminated by signal %d\n", WTERMSIG(status));
    }
  }

  return 0;
}