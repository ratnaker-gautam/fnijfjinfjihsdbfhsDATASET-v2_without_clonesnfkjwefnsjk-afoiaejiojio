//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
  char *line, *args[100];
  int status;
  int i, j, k;
  int pipefd[2], pid, pid2;

  while (1) {
    printf("myshell$ ");
    line = NULL;
    size_t linecap = 0;
    getline(&line, &linecap, stdin);

    if (line == NULL || strcmp(line, "\n") == 0) continue;

    j = 0;
    k = 0;
    args[j] = strtok(line, " ");
    while (args[j] != NULL) {
      j++;
      args[j] = strtok(NULL, " ");
    }
    args[j] = NULL;

    for (i = 0; i < j; i++) {
      if (strcmp(args[i], "|") == 0) {
        k = i;
        break;
      }
    }

    if (k != 0) {
      pipe(pipefd);
      pid = fork();
      if (pid == 0) {
        dup2(pipefd[1], 1);
        close(pipefd[0]);
        execlp(args[0], args[0], args[1], NULL);
        exit(0);
      }
      pid2 = fork();
      if (pid2 == 0) {
        dup2(pipefd[0], 0);
        close(pipefd[1]);
        execlp(args[k + 1], args[k + 1], args[k + 2], NULL);
        exit(0);
      }
      close(pipefd[0]);
      close(pipefd[1]);
      waitpid(pid, &status, 0);
      waitpid(pid2, &status, 0);
    } else {
      pid = fork();
      if (pid == 0) {
        execvp(args[0], args);
        exit(0);
      }
      waitpid(pid, &status, 0);
    }
  }

  free(line);
  return 0;
}