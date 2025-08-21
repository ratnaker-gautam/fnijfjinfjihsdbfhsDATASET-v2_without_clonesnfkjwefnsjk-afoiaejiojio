//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold RAM usage information
typedef struct {
  size_t total;      // Total RAM size in bytes
  size_t used;       // Used RAM size in bytes
  size_t free;       // Free RAM size in bytes
  int percentage;    // Percentage of used RAM
} ram_usage_t;

// Function to get RAM usage information
void get_ram_usage(ram_usage_t *ram) {
  // Open the "/proc/meminfo" file
  FILE *fp = fopen("/proc/meminfo", "r");
  if (!fp) {
    perror("Error opening /proc/meminfo");
    exit(EXIT_FAILURE);
  }

  // Read the "MemTotal" and "MemFree" lines
  char line[100];
  while (fgets(line, sizeof(line), fp)) {
    if (strstr(line, "MemTotal:")) {
      sscanf(line, "MemTotal: %lu kB", &ram->total);
    } else if (strstr(line, "MemFree:")) {
      sscanf(line, "MemFree: %lu kB", &ram->free);
    }
  }

  // Calculate the used RAM
  ram->used = ram->total - ram->free;

  // Calculate the percentage of used RAM
  ram->percentage = (int)((double)ram->used / ram->total * 100);

  // Close the file
  fclose(fp);
}

// Function to print RAM usage information
void print_ram_usage(const ram_usage_t *ram) {
  printf("Total RAM: %lu MB\n", ram->total / 1024);
  printf("Used RAM: %lu MB\n", ram->used / 1024);
  printf("Free RAM: %lu MB\n", ram->free / 1024);
  printf("Percentage of used RAM: %d%%\n", ram->percentage);
}

int main() {
  ram_usage_t ram;

  // Get RAM usage information
  get_ram_usage(&ram);

  // Print RAM usage information
  print_ram_usage(&ram);

  return 0;
}