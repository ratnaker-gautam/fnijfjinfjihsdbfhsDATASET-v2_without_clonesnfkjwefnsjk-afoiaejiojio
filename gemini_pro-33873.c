//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_ARGS 1024        
#define MAX_LINE_LEN 10240   

char* args[MAX_ARGS];     
char line[MAX_LINE_LEN];  

int main() {
  while (1) {
    printf("paranoidsh> ");
    fflush(stdout);

    if (fgets(line, MAX_LINE_LEN, stdin) == NULL) {
      break;
    }

    int argc = 0;
    char* token = strtok(line, " \n");
    while (token != NULL && argc < MAX_ARGS) {
      args[argc++] = token;
      token = strtok(NULL, " \n");
    }

    if (argc == 0) {
      continue;
    }

    if (strcmp(args[0], "exit") == 0) {
      break;
    }

    pid_t pid = fork();
    if (pid == -1) {
      perror("fork");
      exit(EXIT_FAILURE);
    } else if (pid > 0) {
      int status;
      waitpid(pid, &status, 0);
      if (WIFEXITED(status)) {
        printf("Child process exited with status %d\n", WEXITSTATUS(status));
      } else if (WIFSIGNALED(status)) {
        printf("Child process terminated by signal %d\n", WTERMSIG(status));
      }
    } else {
      execvp(args[0], args);
      perror("execvp");
      exit(EXIT_FAILURE);
    }
  }

  return 0;
}