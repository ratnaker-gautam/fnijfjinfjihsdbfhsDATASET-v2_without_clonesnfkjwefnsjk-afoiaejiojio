//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Get the total physical RAM on the system
uint64_t get_total_ram() {
  FILE *meminfo = fopen("/proc/meminfo", "r");
  if (meminfo == NULL) {
    perror("Error opening /proc/meminfo");
    exit(1);
  }

  char line[256];
  while (fgets(line, sizeof(line), meminfo) != NULL) {
    if (strncmp(line, "MemTotal:", 9) == 0) {
      uint64_t total_ram;
      sscanf(line, "MemTotal: %lu kB", &total_ram);
      fclose(meminfo);
      return total_ram * 1024;
    }
  }

  fclose(meminfo);
  return 0;
}

// Get the amount of free RAM on the system
uint64_t get_free_ram() {
  FILE *meminfo = fopen("/proc/meminfo", "r");
  if (meminfo == NULL) {
    perror("Error opening /proc/meminfo");
    exit(1);
  }

  char line[256];
  while (fgets(line, sizeof(line), meminfo) != NULL) {
    if (strncmp(line, "MemFree:", 8) == 0) {
      uint64_t free_ram;
      sscanf(line, "MemFree: %lu kB", &free_ram);
      fclose(meminfo);
      return free_ram * 1024;
    }
  }

  fclose(meminfo);
  return 0;
}

// Get the amount of used RAM on the system
uint64_t get_used_ram() {
  return get_total_ram() - get_free_ram();
}

// Print the RAM usage to the console
void print_ram_usage() {
  uint64_t total_ram = get_total_ram();
  uint64_t free_ram = get_free_ram();
  uint64_t used_ram = get_used_ram();

  printf("Total RAM: %lu MB\n", total_ram / 1024 / 1024);
  printf("Free RAM: %lu MB\n", free_ram / 1024 / 1024);
  printf("Used RAM: %lu MB\n", used_ram / 1024 / 1024);
}

int main() {
  // Get the RAM usage
  print_ram_usage();

  return 0;
}