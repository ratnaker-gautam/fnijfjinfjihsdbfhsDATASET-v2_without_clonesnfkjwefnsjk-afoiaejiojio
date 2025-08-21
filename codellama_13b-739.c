//Code Llama-13B DATASET v1.0 Category: System administration ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 10

void sigint_handler(int sig) {
  printf("Received SIGINT\n");
  exit(EXIT_SUCCESS);
}

void sigchld_handler(int sig) {
  int status;
  waitpid(-1, &status, WNOHANG);
  if (WIFEXITED(status)) {
    printf("Child process exited with status %d\n", WEXITSTATUS(status));
  } else if (WIFSIGNALED(status)) {
    printf("Child process terminated with signal %d\n", WTERMSIG(status));
  }
}

int main(void) {
  int fd, pid, status;
  char cmd[MAX_CMD_LEN], *args[MAX_ARGS];
  struct sigaction sa;

  sa.sa_handler = sigint_handler;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = 0;
  sigaction(SIGINT, &sa, NULL);

  sa.sa_handler = sigchld_handler;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = 0;
  sigaction(SIGCHLD, &sa, NULL);

  printf("Enter a command: ");
  fgets(cmd, MAX_CMD_LEN, stdin);

  args[0] = strtok(cmd, " ");
  for (int i = 1; i < MAX_ARGS; i++) {
    args[i] = strtok(NULL, " ");
    if (args[i] == NULL) {
      break;
    }
  }

  pid = fork();
  if (pid == 0) {
    execvp(args[0], args);
    printf("execvp failed\n");
    exit(EXIT_FAILURE);
  } else {
    waitpid(pid, &status, 0);
    if (WIFEXITED(status)) {
      printf("Child process exited with status %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
      printf("Child process terminated with signal %d\n", WTERMSIG(status));
    }
  }

  return 0;
}