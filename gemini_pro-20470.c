//GEMINI-pro DATASET v1.0 Category: System administration ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/stat.h>

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <command>\n", argv[0]);
    exit(1);
  }

  int fd[2];
  if (pipe(fd) == -1) {
    perror("pipe");
    exit(1);
  }

  pid_t pid = fork();
  if (pid == -1) {
    perror("fork");
    exit(1);
  }

  if (pid == 0) {
    // Child process
    close(fd[0]);

    dup2(fd[1], STDOUT_FILENO);
    close(fd[1]);

    execlp(argv[1], argv[1], NULL);
    perror("execlp");
    exit(1);
  } else {
    // Parent process
    close(fd[1]);

    char buf[1024];
    while (read(fd[0], buf, sizeof(buf)) > 0) {
      write(STDOUT_FILENO, buf, strlen(buf));
    }

    close(fd[0]);

    int status;
    if (waitpid(pid, &status, 0) == -1) {
      perror("waitpid");
      exit(1);
    }

    if (WIFEXITED(status)) {
      if (WEXITSTATUS(status) != 0) {
        fprintf(stderr, "Command '%s' exited with status %d\n", argv[1], WEXITSTATUS(status));
        exit(1);
      }
    } else {
      fprintf(stderr, "Command '%s' terminated abnormally\n", argv[1]);
      exit(1);
    }
  }

  return 0;
}