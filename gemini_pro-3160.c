//GEMINI-pro DATASET v1.0 Category: System administration ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

int main() {
  // Create a pipe for communication between parent and child processes
  int pipefd[2];
  if (pipe(pipefd) == -1) {
    perror("pipe");
    exit(EXIT_FAILURE);
  }

  // Fork a child process
  pid_t child_pid = fork();
  if (child_pid == -1) {
    perror("fork");
    exit(EXIT_FAILURE);
  }

  // Child process
  if (child_pid == 0) {
    // Close the read end of the pipe
    close(pipefd[0]);

    // Write a message to the parent process
    const char *message = "Hello from the child process!\n";
    write(pipefd[1], message, strlen(message));

    // Close the write end of the pipe
    close(pipefd[1]);

    // Exit the child process
    exit(EXIT_SUCCESS);
  }

  // Parent process
  else {
    // Close the write end of the pipe
    close(pipefd[1]);

    // Read the message from the child process
    char buffer[1024];
    read(pipefd[0], buffer, sizeof(buffer));

    // Print the message
    printf("%s", buffer);

    // Close the read end of the pipe
    close(pipefd[0]);

    // Wait for the child process to finish
    int status;
    waitpid(child_pid, &status, 0);

    // Check the exit status of the child process
    if (WIFEXITED(status) && WEXITSTATUS(status) == EXIT_SUCCESS) {
      printf("Child process exited successfully!\n");
    } else {
      printf("Child process exited with an error!\n");
    }

    // Exit the parent process
    exit(EXIT_SUCCESS);
  }

  return 0;
}