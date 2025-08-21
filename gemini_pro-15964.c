//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: Ada Lovelace
// Ada Lovelace style C RAM usage monitor

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int main() {
  // Define the file path for the memory information file
  const char* mem_info_path = "/proc/meminfo";

  // Open the file for reading
  int fd = open(mem_info_path, O_RDONLY);
  if (fd == -1) {
    perror("Error opening /proc/meminfo");
    exit(EXIT_FAILURE);
  }

  // Read the file contents into a buffer
  char buf[1024];
  ssize_t nread = read(fd, buf, sizeof(buf) - 1);
  if (nread == -1) {
    perror("Error reading /proc/meminfo");
    exit(EXIT_FAILURE);
  }

  // Close the file
  close(fd);

  // Parse the file contents to extract the RAM usage information
  char* line = strtok(buf, "\n");
  while (line != NULL) {
    // Check if the line contains the "MemTotal" or "MemAvailable" field
    if (strstr(line, "MemTotal:") != NULL) {
      // Extract the total RAM size
      char* total_ram_str = strchr(line, ':');
      total_ram_str++;
      unsigned long total_ram = atol(total_ram_str);

      // Print the total RAM size
      printf("Total RAM: %lu KB\n", total_ram);
    } else if (strstr(line, "MemAvailable:") != NULL) {
      // Extract the available RAM size
      char* available_ram_str = strchr(line, ':');
      available_ram_str++;
      unsigned long available_ram = atol(available_ram_str);

      // Print the available RAM size
      printf("Available RAM: %lu KB\n", available_ram);
    }

    // Get the next line
    line = strtok(NULL, "\n");
  }

  return EXIT_SUCCESS;
}