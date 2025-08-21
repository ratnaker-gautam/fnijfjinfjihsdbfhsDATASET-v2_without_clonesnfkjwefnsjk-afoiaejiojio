//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

// Measure RAM usage
int get_ram_usage() {
  FILE *f = fopen("/proc/self/status", "r");
  if (f == NULL) { return -1; }
  char line[256];
  while (fgets(line, sizeof(line), f) != NULL) {
    if (strstr(line, "VmRSS:") != NULL) {
      int ram_usage_kb = 0;
      sscanf(line, "VmRSS: %d kB", &ram_usage_kb);
      fclose(f);
      return ram_usage_kb;
    }
  }
  fclose(f);
  return -1;
}

int main() {
  // Initialize the wasteland
  int ram_usage_kb = 0;
  int time = 0;
  int max_time = 100;

  // Start the scavenging loop
  while (time < max_time) {
    ram_usage_kb = get_ram_usage();
    if (ram_usage_kb < 0) {
      printf("Error: Could not get RAM usage.\n");
      exit(1);
    }

    // Display the scavenging report
    printf("Time: %d, RAM usage: %d kB\n", time, ram_usage_kb);

    // Scavenge for more resources
    int scavenged_ram_kb = rand() % 100;
    ram_usage_kb += scavenged_ram_kb;

    // Handle the apocalypse
    if (ram_usage_kb < 100) {
      printf("Warning: Low RAM resources!\n");
    } else if (ram_usage_kb < 500) {
      printf("Caution: Running out of RAM!\n");
    } else if (ram_usage_kb < 1000) {
      printf("Critical: RAM usage is dangerously high!\n");
    } else {
      printf("Catastrophe: Out of RAM!\n");
      exit(1);
    }

    // Advance time
    time++;
  }

  // Survive the apocalypse
  printf("Survived the RAMpocalypse!\n");
  return 0;
}