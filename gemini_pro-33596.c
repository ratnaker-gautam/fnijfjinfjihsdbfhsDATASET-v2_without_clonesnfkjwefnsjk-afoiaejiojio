//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  // Create a pipe to communicate between the parent and child processes
  int pipefd[2];
  if (pipe(pipefd) == -1) {
    perror("pipe");
    return EXIT_FAILURE;
  }

  // Fork a child process
  pid_t child_pid = fork();
  if (child_pid == -1) {
    perror("fork");
    return EXIT_FAILURE;
  }

  if (child_pid == 0) {
    // Child process

    // Close the read end of the pipe
    close(pipefd[0]);

    // Write a message to the parent process
    const char *message = "Hello from the child process!\n";
    if (write(pipefd[1], message, strlen(message)) == -1) {
      perror("write");
      return EXIT_FAILURE;
    }

    // Close the write end of the pipe
    close(pipefd[1]);

    // Exit the child process
    exit(EXIT_SUCCESS);
  } else {
    // Parent process

    // Close the write end of the pipe
    close(pipefd[1]);

    // Read the message from the child process
    char buffer[1024];
    if (read(pipefd[0], buffer, sizeof(buffer)) == -1) {
      perror("read");
      return EXIT_FAILURE;
    }

    // Print the message from the child process
    printf("%s", buffer);

    // Close the read end of the pipe
    close(pipefd[0]);

    // Wait for the child process to exit
    int status;
    if (waitpid(child_pid, &status, 0) == -1) {
      perror("waitpid");
      return EXIT_FAILURE;
    }

    if (WIFEXITED(status)) {
      // Child process exited normally
      printf("Child process exited with status %d\n", WEXITSTATUS(status));
    } else {
      // Child process exited abnormally
      printf("Child process exited abnormally\n");
    }
  }

  return EXIT_SUCCESS;
}