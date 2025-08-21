//GEMINI-pro DATASET v1.0 Category: Basic Unix-like Shell ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
  char *romeo = "Romeo, Romeo! Wherefore art thou Romeo?";
  char *juliet = "Deny thy father and refuse thy name; Or, if thou wilt not, be but sworn my love, And I'll no longer be a Capulet.";

  int pipefd[2];
  if (pipe(pipefd) == -1) {
    perror("pipe");
    exit(EXIT_FAILURE);
  }

  pid_t child_pid = fork();
  if (child_pid == -1) {
    perror("fork");
    exit(EXIT_FAILURE);
  } else if (child_pid == 0) {
    // Child process
    close(pipefd[1]);  // Close write end

    char buf[1024];
    int nread;
    while ((nread = read(pipefd[0], buf, sizeof(buf))) > 0) {
      write(STDOUT_FILENO, buf, nread);
    }

    if (nread == -1) {
      perror("read");
      exit(EXIT_FAILURE);
    }

    close(pipefd[0]);  // Close read end

    exit(EXIT_SUCCESS);
  } else {
    // Parent process
    close(pipefd[0]);  // Close read end

    write(pipefd[1], romeo, strlen(romeo));
    write(pipefd[1], "\n", 1);
    write(pipefd[1], juliet, strlen(juliet));
    write(pipefd[1], "\n", 1);

    close(pipefd[1]);  // Close write end

    int status;
    waitpid(child_pid, &status, 0);

    if (WIFEXITED(status)) {
      if (WEXITSTATUS(status) != EXIT_SUCCESS) {
        fprintf(stderr, "Child process exited with error code %d\n", WEXITSTATUS(status));
        exit(EXIT_FAILURE);
      }
    } else {
      fprintf(stderr, "Child process exited abnormally\n");
      exit(EXIT_FAILURE);
    }

    exit(EXIT_SUCCESS);
  }

  return 0;
}