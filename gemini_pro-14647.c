//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
  // Variables to store the command and its arguments
  char *command;
  char **args;

  // Parse the command and its arguments from the command line
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <command> [arguments]\n", argv[0]);
    return 1;
  }
  command = argv[1];
  args = &argv[1];

  // Create a child process to execute the command
  pid_t pid = fork();
  if (pid == -1) {
    perror("fork");
    return 1;
  }

  // Child process
  if (pid == 0) {
    // Execute the command
    execvp(command, args);
    perror("execvp");
    exit(1);
  }

  // Parent process
  else {
    // Wait for the child process to finish
    int status;
    waitpid(pid, &status, 0);

    // Print the exit status of the child process
    if (WIFEXITED(status)) {
      printf("Child process exited with status %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
      printf("Child process terminated by signal %d\n", WTERMSIG(status));
    }
  }

  return 0;
}