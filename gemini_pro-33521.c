//GEMINI-pro DATASET v1.0 Category: System administration ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <string.h>

int main() {
  // Create a pipe for communication
  int pipefd[2];
  if (pipe(pipefd) == -1) {
    perror("pipe");
    return 1;
  }

  // Fork a child process
  pid_t child_pid = fork();
  if (child_pid == -1) {
    perror("fork");
    return 1;
  }

  // Child process: Romeo
  if (child_pid == 0) {
    // Close the write end of the pipe
    close(pipefd[1]);

    // Open a file for reading
    int fd = open("romeo.txt", O_RDONLY);
    if (fd == -1) {
      perror("open");
      return 1;
    }

    // Read from the file and write to the pipe
    char buf[1024];
    while (read(fd, buf, sizeof(buf)) > 0) {
      write(pipefd[0], buf, strlen(buf));
    }

    // Close the file and the read end of the pipe
    close(fd);
    close(pipefd[0]);

    return 0;
  }

  // Parent process: Juliet
  else {
    // Close the read end of the pipe
    close(pipefd[0]);

    // Open a file for writing
    int fd = open("juliet.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
      perror("open");
      return 1;
    }

    // Read from the pipe and write to the file
    char buf[1024];
    while (read(pipefd[1], buf, sizeof(buf)) > 0) {
      write(fd, buf, strlen(buf));
    }

    // Close the file and the write end of the pipe
    close(fd);
    close(pipefd[1]);

    // Wait for the child process to finish
    int status;
    waitpid(child_pid, &status, 0);

    return 0;
  }
}