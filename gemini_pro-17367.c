//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define RAM_USAGE_MONITOR_REFRESH_RATE 1000 // in milliseconds

int main() {
  // Open the "/proc/meminfo" file for reading
  int meminfo_fd = open("/proc/meminfo", O_RDONLY);
  if (meminfo_fd == -1) {
    perror("open");
    return EXIT_FAILURE;
  }

  // Allocate a buffer for reading the "/proc/meminfo" file
  char *meminfo_buffer = malloc(1024);
  if (meminfo_buffer == NULL) {
    perror("malloc");
    return EXIT_FAILURE;
  }

  // Read the "/proc/meminfo" file
  ssize_t meminfo_bytes_read = read(meminfo_fd, meminfo_buffer, 1024);
  if (meminfo_bytes_read == -1) {
    perror("read");
    return EXIT_FAILURE;
  }

  // Close the "/proc/meminfo" file
  close(meminfo_fd);

  // Parse the "/proc/meminfo" file
  uint64_t total_ram = 0;
  uint64_t free_ram = 0;
  uint64_t buffers_ram = 0;
  uint64_t cached_ram = 0;
  char *line = meminfo_buffer;
  while (line != NULL) {
    // Get the next line
    char *newline = strchr(line, '\n');
    if (newline != NULL) {
      *newline = '\0';
    }

    // Parse the line
    if (strncmp(line, "MemTotal:", 9) == 0) {
      total_ram = strtoull(line + 9, NULL, 10);
    } else if (strncmp(line, "MemFree:", 8) == 0) {
      free_ram = strtoull(line + 8, NULL, 10);
    } else if (strncmp(line, "Buffers:", 8) == 0) {
      buffers_ram = strtoull(line + 8, NULL, 10);
    } else if (strncmp(line, "Cached:", 7) == 0) {
      cached_ram = strtoull(line + 7, NULL, 10);
    }

    // Get the next line
    line = newline + 1;
  }

  // Calculate the used RAM
  uint64_t used_ram = total_ram - free_ram - buffers_ram - cached_ram;

  // Print the RAM usage
  printf("Total RAM: %llu MB\n", total_ram / 1024 / 1024);
  printf("Free RAM: %llu MB\n", free_ram / 1024 / 1024);
  printf("Used RAM: %llu MB\n", used_ram / 1024 / 1024);

  // Free the buffer
  free(meminfo_buffer);

  // Sleep for the refresh rate
  usleep(RAM_USAGE_MONITOR_REFRESH_RATE * 1000);

  // Repeat the process
  return main();
}