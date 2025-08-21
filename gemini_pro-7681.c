//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include <sys/sysinfo.h>

int main() {
  // Open the proc file system
  int fd = open("/proc/stat", O_RDONLY);
  if (fd == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Read the first line of the proc file system
  char proc[1024];
  if (read(fd, proc, sizeof(proc)) == -1) {
    perror("read");
    return EXIT_FAILURE;
  }

  // Close the proc file system
  close(fd);

  // Parse the first line of the proc file system
  char *p = proc;
  char *fields[10];
  int i = 0;
  while (*p != '\n' && i < 10) {
    fields[i++] = p;
    while (*p != ' ') p++;
    *p++ = '\0';
  }

  // Get the total CPU time
  long long total_cpu_time = 0;
  for (i = 1; i < 10; i++) {
    total_cpu_time += atoll(fields[i]);
  }

  // Get the idle CPU time
  long long idle_cpu_time = atoll(fields[4]);

  // Calculate the CPU usage
  double cpu_usage = (double)(total_cpu_time - idle_cpu_time) / total_cpu_time * 100.0;

  // Get the current time
  time_t current_time = time(NULL);
  struct tm *current_tm = localtime(&current_time);

  // Print the CPU usage
  printf("%02d:%02d:%02d CPU usage: %.2f%%\n", current_tm->tm_hour, current_tm->tm_min, current_tm->tm_sec, cpu_usage);

  return EXIT_SUCCESS;
}