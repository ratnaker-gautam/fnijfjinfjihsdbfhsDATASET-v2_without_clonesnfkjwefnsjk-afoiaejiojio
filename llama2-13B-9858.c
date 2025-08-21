//LLAMA2-13B DATASET v1.0 Category: CPU usage monitor ; Style: grateful
#include <stdio.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CPU_THRESHOLD 80
#define GRATITUDE_MESSAGE "Thank you, CPU, for your tireless efforts! 🙏🏼"

void monitor_cpu_usage() {
  int pid = getpid();
  struct timespec start, end;
  double cpu_usage;

  // Start the timer
  clock_gettime(CLOCK_MONOTONIC, &start);

  // Run the CPU-intensive task
  for (int i = 0; i < 1000; i++) {
    // Do some CPU-intensive calculations here
    for (int j = 0; j < 1000000; j++) {
      double x = 2 + i * j;
      double y = 3 + i * j;
      double z = x * y;
    }
  }

  // End the timer
  clock_gettime(CLOCK_MONOTONIC, &end);

  // Calculate the CPU usage
  cpu_usage = (double)end.tv_sec - (double)start.tv_sec;
  cpu_usage /= 1000000; // Convert to milliseconds
  cpu_usage *= 100; // Convert to percentage

  // Print the CPU usage and gratitude message
  if (cpu_usage > CPU_THRESHOLD) {
    printf("%.2f%% CPU usage! 😱 %s\n", cpu_usage, GRATITUDE_MESSAGE);
  } else {
    printf("%.2f%% CPU usage. 😌 %s\n", cpu_usage, GRATITUDE_MESSAGE);
  }
}

int main() {
  while (1) {
    monitor_cpu_usage();
    sleep(1); // Run the CPU monitor every second
  }
  return 0;
}