//GEMINI-pro DATASET v1.0 Category: Interprocess communication ; Style: happy
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char* argv[]) {
  printf("Yay! We're making a happy IPC program!\n");

  // Create a pipe
  int pipefds[2];
  if (pipe(pipefds) == -1) {
    perror("pipe");
    exit(EXIT_FAILURE);
  }

  // Fork a child process
  pid_t child_pid = fork();
  if (child_pid == -1) {
    perror("fork");
    exit(EXIT_FAILURE);
  }

  // Parent process (writes to the pipe)
  if (child_pid > 0) {
    printf("Yay! I'm the parent! I'll write a message to my child.\n");

    // Close the read end of the pipe
    close(pipefds[0]);

    // Write a message to the pipe
    const char* message = "Hello, my dear child!";
    write(pipefds[1], message, strlen(message));

    // Close the write end of the pipe
    close(pipefds[1]);

    // Wait for the child process to finish
    int status;
    waitpid(child_pid, &status, 0);

    if (WIFEXITED(status)) {
      printf("Yay! My child exited with status %d.\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
      printf("Oh no! My child was terminated by signal %d.\n", WTERMSIG(status));
    }
  }

  // Child process (reads from the pipe)
  else {
    printf("Yay! I'm the child! I'm so excited to read a message from my parent!\n");

    // Close the write end of the pipe
    close(pipefds[1]);

    // Read a message from the pipe
    char buffer[1024];
    ssize_t bytes_read = read(pipefds[0], buffer, sizeof(buffer));
    if (bytes_read == -1) {
      perror("read");
      exit(EXIT_FAILURE);
    }

    // Print the message
    printf("Yay! My parent sent me the message: %s\n", buffer);

    // Close the read end of the pipe
    close(pipefds[0]);

    // Exit the child process
    exit(EXIT_SUCCESS);
  }

  return EXIT_SUCCESS;
}