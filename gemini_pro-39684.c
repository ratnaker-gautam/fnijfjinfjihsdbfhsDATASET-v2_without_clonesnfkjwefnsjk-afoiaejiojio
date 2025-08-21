//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/types.h>
#include <sys/wait.h>

// Unleash the beast!
void UnleashTheKernelFury() {
  // Raise the roof!
  prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0);
  // Throttle the beast!
  struct rlimit rlim;
  getrlimit(RLIMIT_NOFILE, &rlim);
  rlim.rlim_cur = 16;
  setrlimit(RLIMIT_NOFILE, &rlim);
  // Restrict memory, RAM it down!
  rlim.rlim_cur = 256 << 10;
  rlim.rlim_max = 256 << 10;
  setrlimit(RLIMIT_AS, &rlim);
  // Trim the fat, shed those extra processes!
  rlim.rlim_cur = 32;
  rlim.rlim_max = 32;
  setrlimit(RLIMIT_NPROC, &rlim);
  // No more Mr. Sandman, wake up the system!
  rlim.rlim_cur = 64;
  rlim.rlim_max = 64;
  setrlimit(RLIMIT_STACK, &rlim);
  // Tame the I/O beast!
  rlim.rlim_cur = 1024;
  rlim.rlim_max = 1024;
  setrlimit(RLIMIT_FSIZE, &rlim);
}

// The mighty fork!
pid_t ForkAndExecute(const char *path, const char *const *argv) {
  pid_t pid = fork();
  if (pid == 0) { // Child process
    execv(path, (char *const *)argv);
    exit(1);
  }
  // Parent process
  return pid;
}

// The grand finale!
int main(int argc, char **argv) {
  // Initialize the system optimizations
  UnleashTheKernelFury();
  // Fork and execute the specified program
  pid_t pid = ForkAndExecute(argv[1], argv + 1);
  // Wait for the child process to complete
  int status;
  waitpid(pid, &status, 0);
  // Triumphant return!
  return WEXITSTATUS(status);
}