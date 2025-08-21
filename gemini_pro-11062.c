//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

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

  if (pid == 0) { // Child process
    close(fd[0]); // Close the read end of the pipe

    // Write a message to the parent process
    const char *message = "Hello from the child process!\n";
    write(fd[1], message, strlen(message));
    close(fd[1]); // Close the write end of the pipe
    exit(EXIT_SUCCESS);
  } else { // Parent process
    close(fd[1]); // Close the write end of the pipe

    // Read the message from the child process
    char buffer[1024];
    ssize_t bytes_read = read(fd[0], buffer, sizeof(buffer));
    if (bytes_read == -1) {
      perror("read");
      exit(EXIT_FAILURE);
    }

    // Print the message
    printf("Message from the child process: %s", buffer);
    close(fd[0]); // Close the read end of the pipe

    // Wait for the child process to finish
    int status;
    wait(&status);

    if (WIFEXITED(status) && WEXITSTATUS(status) == EXIT_SUCCESS) {
      printf("Child process exited successfully\n");
    } else {
      printf("Child process exited with an error\n");
    }
  }

  return EXIT_SUCCESS;
}