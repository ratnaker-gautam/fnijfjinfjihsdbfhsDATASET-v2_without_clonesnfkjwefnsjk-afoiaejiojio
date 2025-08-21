//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_ARGS 10

int main(int argc, char *argv[]) {
  char *args[MAX_ARGS];
  int i, j;

  for (i = 0; i < MAX_ARGS; i++) {
    args[i] = malloc(100 * sizeof(char));
  }

  while (1) {
    printf("$ ");
    fgets(args[0], 100, stdin);

    for (i = 0; i < MAX_ARGS; i++) {
      if (args[i][0] == '\0') {
        break;
      }

      for (j = 0; args[i][j] != '\0' && args[i][j] != ' '; j++) {
        args[i][j] = tolower(args[i][j]);
      }

      args[i][j] = '\0';
    }

    if (strcmp(args[0], "exit") == 0) {
      break;
    }

    pid_t pid = fork();

    if (pid < 0) {
      perror("fork");
      exit(1);
    } else if (pid == 0) {
      execvp(args[0], args);
      perror("execvp");
      exit(1);
    }

    wait(NULL);
  }

  for (i = 0; i < MAX_ARGS; i++) {
    free(args[i]);
  }

  return 0;
}