//Gemma-7B DATASET v1.0 Category: CPU usage monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_PROC 10
#define MAX_MEM 1024

int main() {
  int pids[MAX_PROC];
  char ps[MAX_PROC][256];
  int mem_usage[MAX_PROC];
  time_t tstart, tend;
  char banner[] = "CPU Usage Monitor";

  // Allocate memory for process information
  for (int i = 0; i < MAX_PROC; i++) {
    pids[i] = -1;
    ps[i][0] = '\0';
    mem_usage[i] = 0;
  }

  // Print banner
  printf("%s\n", banner);

  // Start timer
  tstart = time(NULL);

  // Loop to collect data
  while (1) {
    for (int i = 0; i < MAX_PROC; i++) {
      if (pids[i] == -1) {
        // Get process ID and name
        pids[i] = fork();
        sprintf(ps[i], "/proc/pid/%d/stat", pids[i]);
      }

      // Calculate memory usage
      mem_usage[i] = get_mem_usage(ps[i]);
    }

    // End timer
    tend = time(NULL);

    // Calculate CPU usage
    for (int i = 0; i < MAX_PROC; i++) {
      printf("Process: %s, CPU Usage: %.2f%%\n", ps[i], (mem_usage[i] / tend - tstart) * 100.0);
    }

    // Sleep for a while
    sleep(1);
  }

  return 0;
}

int get_mem_usage(char *proc_file) {
  FILE *fp;
  int mem_usage;

  fp = fopen(proc_file, "r");
  fscanf(fp, "VmSize:%d", &mem_usage);
  fclose(fp);

  return mem_usage;
}