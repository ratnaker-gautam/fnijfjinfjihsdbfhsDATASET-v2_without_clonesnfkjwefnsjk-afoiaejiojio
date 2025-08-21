//Code Llama-13B DATASET v1.0 Category: System administration ; Style: ultraprecise
/*
 * Program: Unique C System Administration Program
 * Author: [Your Name]
 * Date: [Today's Date]
 * Purpose: To demonstrate system administration skills in a unique way.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_ARGS 10
#define MAX_CMD_LEN 100

int main(int argc, char *argv[]) {
  char command[MAX_CMD_LEN];
  char *args[MAX_ARGS];
  int num_args;
  int status;

  while (1) {
    printf("Enter a command: ");
    fgets(command, MAX_CMD_LEN, stdin);

    num_args = 0;
    args[num_args++] = strtok(command, " ");
    while (args[num_args - 1] != NULL) {
      args[num_args++] = strtok(NULL, " ");
    }

    pid_t pid = fork();
    if (pid == 0) {
      execvp(args[0], args);
      perror("execvp");
      exit(EXIT_FAILURE);
    } else if (pid < 0) {
      perror("fork");
      exit(EXIT_FAILURE);
    }

    waitpid(pid, &status, 0);

    if (WIFEXITED(status)) {
      printf("Program exited with status %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
      printf("Program terminated by signal %d\n", WTERMSIG(status));
    }
  }

  return 0;
}