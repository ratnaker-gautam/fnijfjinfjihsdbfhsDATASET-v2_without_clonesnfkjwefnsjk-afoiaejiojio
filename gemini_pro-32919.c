//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
  int pipe_fd[2];
  char message[1024];

  // Create the pipe
  if (pipe(pipe_fd) == -1) {
    perror("pipe");
    return EXIT_FAILURE;
  }

  // Fork a child process
  pid_t child_pid = fork();
  if (child_pid == -1) {
    perror("fork");
    return EXIT_FAILURE;
  }

  if (child_pid == 0) { // Child process
    // Close the read end of the pipe
    close(pipe_fd[0]);

    // Write a message to the pipe
    sprintf(message, "Greetings from the child process!");
    if (write(pipe_fd[1], message, strlen(message) + 1) == -1) {
      perror("write");
      return EXIT_FAILURE;
    }

    // Close the write end of the pipe
    close(pipe_fd[1]);

    // Exit the child process
    return EXIT_SUCCESS;
  } else { // Parent process
    // Close the write end of the pipe
    close(pipe_fd[1]);

    // Read the message from the pipe
    if (read(pipe_fd[0], message, sizeof(message)) == -1) {
      perror("read");
      return EXIT_FAILURE;
    }

    // Print the message
    printf("%s\n", message);

    // Close the read end of the pipe
    close(pipe_fd[0]);

    // Wait for the child process to finish
    wait(NULL);

    return EXIT_SUCCESS;
  }
}