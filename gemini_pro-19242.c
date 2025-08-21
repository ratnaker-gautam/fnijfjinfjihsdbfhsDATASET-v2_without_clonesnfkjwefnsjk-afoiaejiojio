//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

int main() {
  // Create a pipe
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
    
    // Write a message to the pipe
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

    // Read a message from the pipe
    char buffer[1024];
    read(pipefd[0], buffer, sizeof(buffer));

    // Print the message
    printf("%s", buffer);

    // Close the read end of the pipe
    close(pipefd[0]);
    
    // Wait for the child process to exit
    int status;
    waitpid(child_pid, &status, 0);
  }

  return EXIT_SUCCESS;
}