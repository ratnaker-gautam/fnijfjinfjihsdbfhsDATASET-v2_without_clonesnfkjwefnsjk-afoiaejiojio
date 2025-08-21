//GEMINI-pro DATASET v1.0 Category: System administration ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
  // Create a pipe for communication between the parent and child processes.
  int pipefds[2];
  if (pipe(pipefds) == -1) {
    perror("pipe");
    exit(EXIT_FAILURE);
  }

  // Fork a child process.
  pid_t child_pid = fork();
  if (child_pid == -1) {
    perror("fork");
    exit(EXIT_FAILURE);
  }

  // In the parent process, close the write end of the pipe.
  if (close(pipefds[1]) == -1) {
    perror("close");
    exit(EXIT_FAILURE);
  }

  // In the parent process, read from the read end of the pipe.
  char buffer[1024];
  ssize_t bytes_read;
  while ((bytes_read = read(pipefds[0], buffer, sizeof(buffer))) > 0) {
    // Write the data received from the child process to stdout.
    if (write(STDOUT_FILENO, buffer, bytes_read) == -1) {
      perror("write");
      exit(EXIT_FAILURE);
    }
  }

  // In the parent process, close the read end of the pipe.
  if (close(pipefds[0]) == -1) {
    perror("close");
    exit(EXIT_FAILURE);
  }

  // Wait for the child process to terminate.
  int status;
  if (waitpid(child_pid, &status, 0) == -1) {
    perror("waitpid");
    exit(EXIT_FAILURE);
  }

  // In the child process, close the read end of the pipe.
  if (close(pipefds[0]) == -1) {
    perror("close");
    exit(EXIT_FAILURE);
  }

  // In the child process, write to the write end of the pipe.
  if (write(pipefds[1], "Hello from the child process!\n", 30) == -1) {
    perror("write");
    exit(EXIT_FAILURE);
  }

  // In the child process, close the write end of the pipe.
  if (close(pipefds[1]) == -1) {
    perror("close");
    exit(EXIT_FAILURE);
  }

  return EXIT_SUCCESS;
}