//GEMINI-pro DATASET v1.0 Category: System administration ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <signal.h>

// Function to handle the SIGCHLD signal
void sigchld_handler(int signo) {
  int status;
  // Wait for any child processes that have exited
  while (waitpid(-1, &status, WNOHANG) > 0) {
    // Check if the child process exited normally
    if (WIFEXITED(status)) {
      // Get the exit status of the child process
      int exit_status = WEXITSTATUS(status);
      // Print the exit status of the child process
      printf("Child process exited with status %d\n", exit_status);
    }
    // Check if the child process was terminated by a signal
    else if (WIFSIGNALED(status)) {
      // Get the signal that terminated the child process
      int signal_number = WTERMSIG(status);
      // Print the signal number that terminated the child process
      printf("Child process was terminated by signal %d\n", signal_number);
    }
  }
}

int main() {
  // Register the SIGCHLD signal handler
  if (signal(SIGCHLD, sigchld_handler) == SIG_ERR) {
    perror("Error registering SIGCHLD signal handler");
    exit(EXIT_FAILURE);
  }

  // Create a child process
  pid_t child_pid = fork();
  if (child_pid == -1) {
    perror("Error creating child process");
    exit(EXIT_FAILURE);
  }

  // If this is the child process
  if (child_pid == 0) {
    // Sleep for 5 seconds
    sleep(5);
    // Exit the child process with exit status 0
    exit(0);
  }

  // If this is the parent process
  else {
    // Wait for the child process to exit
    int status;
    waitpid(child_pid, &status, 0);

    // Check if the child process exited normally
    if (WIFEXITED(status)) {
      // Get the exit status of the child process
      int exit_status = WEXITSTATUS(status);
      // Print the exit status of the child process
      printf("Child process exited with status %d\n", exit_status);
    }
    // Check if the child process was terminated by a signal
    else if (WIFSIGNALED(status)) {
      // Get the signal that terminated the child process
      int signal_number = WTERMSIG(status);
      // Print the signal number that terminated the child process
      printf("Child process was terminated by signal %d\n", signal_number);
    }
  }

  return 0;
}