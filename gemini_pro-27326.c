//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
  // Create a pipe for communication
  int fd[2];
  if (pipe(fd) == -1) {
    perror("pipe");
    exit(EXIT_FAILURE);
  }

  // Fork a child process
  pid_t pid = fork();
  if (pid == -1) {
    perror("fork");
    exit(EXIT_FAILURE);
  }

  // Romeo (parent process)
  if (pid > 0) {
    // Close the write end of the pipe
    close(fd[1]);

    // Read from the pipe and print the message
    char buf[1024];
    int nbytes = read(fd[0], buf, sizeof(buf));
    if (nbytes == -1) {
      perror("read");
      exit(EXIT_FAILURE);
    }
    printf("Romeo: %s", buf);
  }
  // Juliet (child process)
  else {
    // Close the read end of the pipe
    close(fd[0]);

    // Write a message to the pipe
    const char *message = "My dearest Romeo,\nI love thee!\n";
    int nbytes = write(fd[1], message, strlen(message));
    if (nbytes == -1) {
      perror("write");
      exit(EXIT_FAILURE);
    }
  }

  // Close the pipe
  close(fd[0]);
  close(fd[1]);

  // Wait for the child process to complete
  if (pid > 0) {
    int status;
    waitpid(pid, &status, 0);
  }

  return EXIT_SUCCESS;
}