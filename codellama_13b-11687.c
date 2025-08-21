//Code Llama-13B DATASET v1.0 Category: Interprocess communication ; Style: shocked
#include <stdio.h>
  #include <stdlib.h>
  #include <unistd.h>
  #include <sys/types.h>
  #include <sys/wait.h>
  #include <string.h>

  #define BUFSIZE 1024

  int main(int argc, char *argv[]) {
    int pipefd[2];
    pid_t pid;
    char buf[BUFSIZE];
    int status;

    if (pipe(pipefd) == -1) {
      perror("pipe");
      exit(EXIT_FAILURE);
    }

    if ((pid = fork()) == -1) {
      perror("fork");
      exit(EXIT_FAILURE);
    }

    if (pid == 0) {
      // Child process
      close(pipefd[0]);
      dup2(pipefd[1], STDOUT_FILENO);
      execlp("ls", "ls", "-l", (char *)NULL);
      perror("exec");
      exit(EXIT_FAILURE);
    } else {
      // Parent process
      close(pipefd[1]);
      dup2(pipefd[0], STDIN_FILENO);
      execlp("grep", "grep", ".*.c$", (char *)NULL);
      perror("exec");
      exit(EXIT_FAILURE);
    }

    if (waitpid(pid, &status, 0) == -1) {
      perror("waitpid");
      exit(EXIT_FAILURE);
    }

    if (WIFEXITED(status)) {
      printf("Child exited with status %d\n", WEXITSTATUS(status));
    } else {
      printf("Child terminated abnormally\n");
    }

    return 0;
  }