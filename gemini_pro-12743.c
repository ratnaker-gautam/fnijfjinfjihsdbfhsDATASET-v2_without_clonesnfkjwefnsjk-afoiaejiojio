//GEMINI-pro DATASET v1.0 Category: System administration ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
  pid_t child_pid;
  int status;

  if ((child_pid = fork()) == -1) {
    perror("fork");
    exit(EXIT_FAILURE);
  }

  if (child_pid == 0) {
    // Child process

    // Become a deamon
    setsid();

    // Change the working directory
    chdir("/");

    // Close all open file descriptors
    for (int i = 3; i < sysconf(_SC_OPEN_MAX); i++) {
      close(i);
    }

    // Execute the desired command
    execlp("ping", "ping", "-c", "10", "google.com", NULL);

    // If execlp() returns, there was an error
    perror("execlp");
    exit(EXIT_FAILURE);
  } else {
    // Parent process

    // Wait for the child process to finish
    waitpid(child_pid, &status, 0);

    // Check the exit status of the child process
    if (WIFEXITED(status)) {
      printf("Child process exited with status %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
      printf("Child process was killed by signal %d\n", WTERMSIG(status));
    } else {
      printf("Child process exited with an unknown status\n");
    }
  }

  return EXIT_SUCCESS;
}