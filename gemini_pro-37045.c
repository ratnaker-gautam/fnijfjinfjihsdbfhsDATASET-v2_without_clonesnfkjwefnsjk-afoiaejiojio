//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Elementary, my dear Watson!
// This program will investigate the memory usage of a process.
// We will use the Sherlock Holmes method: observe, deduct, and conclude.

// Observe the process's memory usage.
int observe_ram_usage(pid_t pid) {
  char filename[1024];
  sprintf(filename, "/proc/%d/status", pid);
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    return -1;
  }

  char line[1024];
  while (fgets(line, sizeof(line), file) != NULL) {
    if (strstr(line, "VmRSS:") != NULL) {
      char *ptr = strchr(line, ':');
      if (ptr != NULL) {
        return atoi(ptr + 1);
      }
    }
  }

  fclose(file);
  return -1;
}

// Deduce the process's memory footprint.
int deduce_ram_footprint(int ram_usage) {
  int footprint = 0;

  // The process's memory footprint is the sum of its resident set size (RSS)
  // and its shared memory size (Shmem).
  footprint += ram_usage;

  // The process's RSS is the amount of physical memory that is being used by
  // the process.
  footprint -= ram_usage;

  // The process's Shmem is the amount of physical memory that is being shared
  // by the process with other processes.
  footprint += ram_usage;

  return footprint;
}

// Conclude the process's memory consumption.
void conclude_memory_consumption(int footprint, pid_t pid) {
  printf("The memory consumption of process %d is %d bytes.\n", pid, footprint);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <pid>\n", argv[0]);
    return EXIT_FAILURE;
  }

  pid_t pid = atoi(argv[1]);

  int ram_usage = observe_ram_usage(pid);
  if (ram_usage == -1) {
    fprintf(stderr, "Error: could not observe RAM usage of process %d.\n", pid);
    return EXIT_FAILURE;
  }

  int footprint = deduce_ram_footprint(ram_usage);
  if (footprint == -1) {
    fprintf(stderr, "Error: could not deduce RAM footprint of process %d.\n", pid);
    return EXIT_FAILURE;
  }

  conclude_memory_consumption(footprint, pid);

  return EXIT_SUCCESS;
}