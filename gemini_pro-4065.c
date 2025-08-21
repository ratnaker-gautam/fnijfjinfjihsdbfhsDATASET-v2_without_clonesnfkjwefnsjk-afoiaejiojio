//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

int main() {
  int fd[2];
  if (pipe(fd) == -1) {
    perror("pipe");
    exit(EXIT_FAILURE);
  }

  pid_t pid = fork();
  if (pid == -1) {
    perror("fork");
    exit(EXIT_FAILURE);
  }

  if (pid == 0) { // child process
    close(fd[0]); // close read end

    char *message = "Hello from child process!\n";
    if (write(fd[1], message, strlen(message)) == -1) {
      perror("write");
      exit(EXIT_FAILURE);
    }

    close(fd[1]); // close write end
    exit(EXIT_SUCCESS);
  } else { // parent process
    close(fd[1]); // close write end

    char buffer[1024];
    if (read(fd[0], buffer, sizeof(buffer)) == -1) {
      perror("read");
      exit(EXIT_FAILURE);
    }

    printf("Received message from child process: %s", buffer);

    close(fd[0]); // close read end
    wait(NULL); // wait for child to complete
  }

  return EXIT_SUCCESS;
}