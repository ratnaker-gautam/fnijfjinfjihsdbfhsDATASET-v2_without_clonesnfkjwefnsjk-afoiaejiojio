//LLAMA2-13B DATASET v1.0 Category: CPU usage monitor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <time.h>

#define CPU_THRESHOLD 75 // %

// Global variables
float cpu_usage = 0;
float last_cpu_usage = 0;
float avg_cpu_usage = 0;
int sleep_time = 1000; // 1 second

void get_cpu_usage() {
  // Get current CPU usage
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  long int now = ts.tv_sec;
  long int elapsed = now - last_cpu_usage;
  last_cpu_usage = now;

  // Calculate CPU usage
  float usage = (float)elapsed / sleep_time * 100;

  // Update global variables
  cpu_usage = usage;
  avg_cpu_usage = (cpu_usage + avg_cpu_usage) / 2;

  // Print CPU usage
  printf("CPU Usage: %3.2f %%\n", cpu_usage);
}

int main() {
  // Initialize global variables
  last_cpu_usage = clock();
  avg_cpu_usage = 0;

  while (1) {
    // Get CPU usage
    get_cpu_usage();

    // Check if CPU usage is above threshold
    if (cpu_usage > CPU_THRESHOLD) {
      // Print warning message
      printf("CPU usage above threshold!%s\n",
             cpu_usage > CPU_THRESHOLD ? " Warning!" : "");
    }

    // Sleep for 1 second
    usleep(sleep_time * 1000);
  }

  return 0;
}