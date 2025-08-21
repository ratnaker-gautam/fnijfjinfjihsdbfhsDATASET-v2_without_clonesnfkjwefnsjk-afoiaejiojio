//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFSIZE 4096

int main() {
  int fd, bytes_read;
  char buf[BUFSIZE];

  // Open the /proc/meminfo file to read the RAM information
  fd = open("/proc/meminfo", O_RDONLY);
  if (fd == -1) {
    perror("open");
    exit(EXIT_FAILURE);
  }

  // Read the first line of the file, which contains the total RAM information
  bytes_read = read(fd, buf, BUFSIZE);
  if (bytes_read == -1) {
    perror("read");
    exit(EXIT_FAILURE);
  }

  // Parse the first line to get the total RAM size
  unsigned long total_ram;
  sscanf(buf, "MemTotal: %lu kB", &total_ram);

  // Read the second line of the file, which contains the free RAM information
  bytes_read = read(fd, buf, BUFSIZE);
  if (bytes_read == -1) {
    perror("read");
    exit(EXIT_FAILURE);
  }

  // Parse the second line to get the free RAM size
  unsigned long free_ram;
  sscanf(buf, "MemFree: %lu kB", &free_ram);

  // Calculate the used RAM size
  unsigned long used_ram = total_ram - free_ram;

  // Print the RAM usage information
  printf("Total RAM: %lu kB\n", total_ram);
  printf("Free RAM: %lu kB\n", free_ram);
  printf("Used RAM: %lu kB\n", used_ram);

  // Close the /proc/meminfo file
  close(fd);

  return EXIT_SUCCESS;
}