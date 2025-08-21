//GEMINI-pro DATASET v1.0 Category: System administration ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
  if (argc < 3) {
    fprintf(stderr, "Usage: %s <command> <arguments>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Create a child process to execute the command.
  pid_t child_pid = fork();
  if (child_pid == -1) {
    perror("fork");
    return EXIT_FAILURE;
  }

  if (child_pid == 0) {
    // This is the child process.

    // Replace the child process's image with the specified command.
    if (execvp(argv[1], argv + 1) == -1) {
      perror("execvp");
      return EXIT_FAILURE;
    }
  } else {
    // This is the parent process.

    // Wait for the child process to exit.
    int status;
    if (waitpid(child_pid, &status, 0) == -1) {
      perror("waitpid");
      return EXIT_FAILURE;
    }

    // Check the child process's exit status.
    if (WIFEXITED(status)) {
      printf("Child process exited with status %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
      printf("Child process was terminated by signal %d\n", WTERMSIG(status));
    } else {
      printf("Child process exited with unknown status\n");
    }
  }

  return EXIT_SUCCESS;
}