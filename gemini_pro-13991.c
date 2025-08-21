//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

// Define the maximum size of the memory usage string
#define MEM_USAGE_STRING_SIZE 1024

// Function to get the memory usage string
char* get_memory_usage_string() {
  // Open the "/proc/meminfo" file
  int fd = open("/proc/meminfo", O_RDONLY);
  if (fd == -1) {
    perror("open");
    return NULL;
  }

  // Allocate a buffer to store the memory usage string
  char* buf = malloc(MEM_USAGE_STRING_SIZE);
  if (buf == NULL) {
    perror("malloc");
    close(fd);
    return NULL;
  }

  // Read the memory usage string from the file
  ssize_t bytes_read = read(fd, buf, MEM_USAGE_STRING_SIZE - 1);
  if (bytes_read == -1) {
    perror("read");
    free(buf);
    close(fd);
    return NULL;
  }

  // Close the file
  close(fd);

  // Terminate the string with a null character
  buf[bytes_read] = '\0';

  // Return the memory usage string
  return buf;
}

// Function to parse the memory usage string
int parse_memory_usage_string(char* str, unsigned long long* total_ram, unsigned long long* used_ram, unsigned long long* free_ram) {
  // Parse the total RAM
  char* total_ram_str = strstr(str, "MemTotal:");
  if (total_ram_str == NULL) {
    return -1;
  }
  sscanf(total_ram_str, "MemTotal: %llu kB", total_ram);

  // Parse the used RAM
  char* used_ram_str = strstr(str, "MemUsed:");
  if (used_ram_str == NULL) {
    return -1;
  }
  sscanf(used_ram_str, "MemUsed: %llu kB", used_ram);

  // Parse the free RAM
  char* free_ram_str = strstr(str, "MemFree:");
  if (free_ram_str == NULL) {
    return -1;
  }
  sscanf(free_ram_str, "MemFree: %llu kB", free_ram);

  // Return 0 on success
  return 0;
}

// Main function
int main() {
  // Get the memory usage string
  char* mem_usage_str = get_memory_usage_string();
  if (mem_usage_str == NULL) {
    return -1;
  }

  // Parse the memory usage string
  unsigned long long total_ram, used_ram, free_ram;
  int ret = parse_memory_usage_string(mem_usage_str, &total_ram, &used_ram, &free_ram);
  if (ret != 0) {
    perror("parse_memory_usage_string");
    free(mem_usage_str);
    return -1;
  }

  // Print the memory usage
  printf("Total RAM: %llu kB\n", total_ram);
  printf("Used RAM: %llu kB\n", used_ram);
  printf("Free RAM: %llu kB\n", free_ram);

  // Free the memory usage string
  free(mem_usage_str);

  // Return 0 on success
  return 0;
}