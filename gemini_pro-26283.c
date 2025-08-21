//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int main() {
  // Open the /proc/stat file for reading
  int fd = open("/proc/stat", O_RDONLY);
  if (fd == -1) {
    perror("open");
    exit(EXIT_FAILURE);
  }

  // Read the first line of the file
  char buf[1024];
  ssize_t bytes_read = read(fd, buf, sizeof(buf));
  if (bytes_read == -1) {
    perror("read");
    exit(EXIT_FAILURE);
  }

  // Close the file
  close(fd);

  // Parse the first line of the file
  char *fields[10];
  int num_fields = 0;
  char *field = strtok(buf, " ");
  while (field) {
    fields[num_fields++] = field;
    field = strtok(NULL, " ");
  }

  // Get the user CPU time
  unsigned long long user_time = strtoull(fields[1], NULL, 10);

  // Get the system CPU time
  unsigned long long system_time = strtoull(fields[3], NULL, 10);

  // Get the idle CPU time
  unsigned long long idle_time = strtoull(fields[4], NULL, 10);

  // Calculate the CPU usage
  double cpu_usage = (double)(user_time + system_time) / (user_time + system_time + idle_time);

  // Print the CPU usage
  printf("CPU usage: %.2f%%\n", cpu_usage * 100);

  return 0;
}