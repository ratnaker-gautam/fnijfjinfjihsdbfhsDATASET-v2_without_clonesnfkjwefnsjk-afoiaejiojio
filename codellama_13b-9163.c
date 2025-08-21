//Code Llama-13B DATASET v1.0 Category: System process viewer ; Style: standalone
// System Process Viewer

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
  // Get the process ID of the calling process
  pid_t pid = getpid();

  // Print the process ID
  printf("Process ID: %d\n", pid);

  // Get the parent process ID
  pid_t ppid = getppid();

  // Print the parent process ID
  printf("Parent Process ID: %d\n", ppid);

  // Get the process group ID
  pid_t pgid = getpgid(pid);

  // Print the process group ID
  printf("Process Group ID: %d\n", pgid);

  // Get the session ID
  pid_t sid = getsid(pid);

  // Print the session ID
  printf("Session ID: %d\n", sid);

  // Get the terminal ID
  pid_t tty = tcgetpgrp(STDOUT_FILENO);

  // Print the terminal ID
  printf("Terminal ID: %d\n", tty);

  // Get the process state
  char state;
  int status = 0;
  if (waitpid(pid, &status, WNOHANG) > 0) {
    state = status >> 8;
  }

  // Print the process state
  printf("Process State: %c\n", state);

  // Get the process exit status
  int exit_status = WEXITSTATUS(status);

  // Print the process exit status
  printf("Process Exit Status: %d\n", exit_status);

  return 0;
}