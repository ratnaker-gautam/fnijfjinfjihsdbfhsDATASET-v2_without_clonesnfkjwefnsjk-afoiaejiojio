//GEMINI-pro DATASET v1.0 Category: System administration ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
  // Create a pipe to communicate between the parent and child processes.
  int pipefd[2];
  if (pipe(pipefd) == -1) {
    perror("pipe");
    exit(EXIT_FAILURE);
  }

  // Fork a child process.
  pid_t child_pid = fork();
  if (child_pid == -1) {
    perror("fork");
    exit(EXIT_FAILURE);
  }

  // In the parent process, close the write end of the pipe and read from the read end.
  if (child_pid > 0) {
    close(pipefd[1]);
    char buffer[1024];
    int nbytes;
    while ((nbytes = read(pipefd[0], buffer, sizeof(buffer))) > 0) {
      printf("Parent: %s", buffer);
    }
    if (nbytes == -1) {
      perror("read");
      exit(EXIT_FAILURE);
    }
  }

  // In the child process, close the read end of the pipe and write to the write end.
  else {
    close(pipefd[0]);
    char *message = "Hello from the child!\n";
    int nbytes = write(pipefd[1], message, strlen(message));
    if (nbytes == -1) {
      perror("write");
      exit(EXIT_FAILURE);
    }
  }

  // Close the remaining file descriptor.
  close(pipefd[0]);
  close(pipefd[1]);

  // Wait for the child process to terminate.
  if (child_pid > 0) {
    wait(NULL);
  }

  return EXIT_SUCCESS;
}