//GEMINI-pro DATASET v1.0 Category: System administration ; Style: Linus Torvalds
// Linus Torvalds-style C System Administration Example

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
  // Check if we have enough arguments.
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <command>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  // Fork a child process.
  pid_t child_pid = fork();

  // Check if the fork failed.
  if (child_pid == -1) {
    perror("fork");
    exit(EXIT_FAILURE);
  }

  // If we are the child process, execute the command.
  if (child_pid == 0) {
    execvp(argv[1], argv + 1);
    perror("execvp");
    exit(EXIT_FAILURE);
  }

  // If we are the parent process, wait for the child process to finish.
  int status;
  waitpid(child_pid, &status, 0);

  // Check if the child process exited successfully.
  if (WIFEXITED(status)) {
    if (WEXITSTATUS(status) != 0) {
      fprintf(stderr, "The command '%s' exited with status %d.\n", argv[1], WEXITSTATUS(status));
      exit(EXIT_FAILURE);
    }
  } else {
    fprintf(stderr, "The command '%s' did not exit normally.\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  // Exit the program.
  exit(EXIT_SUCCESS);
}