//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/sysinfo.h>
#include <sys/utsname.h>

int main() {
  // Initialize variables
  struct sysinfo si;
  struct utsname u;
  long long totalMemory, usedMemory, freeMemory, sharedMemory, availableMemory;
  char hostname[256];

  // Get system information
  if (sysinfo(&si) == -1) {
    perror("sysinfo() error");
    return 1;
  }

  // Get hostname
  if (gethostname(hostname, sizeof(hostname)) == -1) {
    perror("gethostname() error");
    return 1;
  }

  // Print system information
  printf("Hostname: %s\n", hostname);
  printf("OS Name: %s\n", u.sysname);
  printf("OS Release: %s\n", u.release);
  printf("OS Version: %s\n", u.version);
  printf("===========================================================\n");

  // Initialize memory information
  totalMemory = si.totalram;
  usedMemory = si.totalram - si.freeram;
  freeMemory = si.freeram;
  sharedMemory = si.sharedram;
  availableMemory = si.freeram + si.bufferram;

  // Print memory information
  printf("Total Memory: %.2Lf GB\n", (double)totalMemory / 1024 / 1024 / 1024);
  printf("Used Memory: %.2Lf GB\n", (double)usedMemory / 1024 / 1024 / 1024);
  printf("Free Memory: %.2Lf GB\n", (double)freeMemory / 1024 / 1024 / 1024);
  printf("Shared Memory: %.2Lf GB\n", (double)sharedMemory / 1024 / 1024 / 1024);
  printf("Available Memory: %.2Lf GB\n", (double)availableMemory / 1024 / 1024 / 1024);
  printf("===========================================================\n");

  // Print process information
  printf("Process ID: %d\n", getpid());
  printf("Parent Process ID: %d\n", getppid());
  printf("Effective User ID: %d\n", geteuid());
  printf("Real User ID: %d\n", getuid());
  printf("Effective Group ID: %d\n", getegid());
  printf("Real Group ID: %d\n", getgid());

  return 0;
}