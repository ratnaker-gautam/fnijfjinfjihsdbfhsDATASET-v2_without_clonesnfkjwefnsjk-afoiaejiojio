//Code Llama-13B DATASET v1.0 Category: Basic Unix-like Shell ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define MAX_CMD_SIZE 256

int main(int argc, char *argv[]) {
  char cmd[MAX_CMD_SIZE];
  char *args[MAX_CMD_SIZE];
  int cmd_len;
  int status;

  while (1) {
    printf("mysh> ");
    fgets(cmd, MAX_CMD_SIZE, stdin);
    cmd_len = strlen(cmd);
    if (cmd_len == 0) {
      break;
    }
    cmd[cmd_len - 1] = '\0';
    if (strcmp(cmd, "exit") == 0) {
      break;
    }
    args[0] = cmd;
    args[1] = NULL;
    if (strchr(cmd, ' ')) {
      char *ptr = cmd;
      int i = 1;
      while (*ptr != '\0') {
        if (*ptr == ' ') {
          *ptr = '\0';
          args[i++] = ptr + 1;
        }
        ptr++;
      }
      args[i] = NULL;
    }
    pid_t pid = fork();
    if (pid == 0) {
      execvp(cmd, args);
      exit(1);
    } else {
      waitpid(pid, &status, 0);
    }
  }

  return 0;
}