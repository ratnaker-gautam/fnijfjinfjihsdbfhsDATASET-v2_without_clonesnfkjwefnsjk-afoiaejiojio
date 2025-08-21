//Gemma-7B DATASET v1.0 Category: RAM usage monitor ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/sysinfo.h>

#define RAM_SIZE 16

struct ram_usage_t {
  int used_kb;
  int free_kb;
  int total_kb;
  int utilization;
};

int main() {
  struct ram_usage_t ram_usage;
  int ram_usage_size = sizeof(ram_usage);
  char ram_usage_file[RAM_SIZE] = "/proc/meminfo";

  FILE *fp = fopen(ram_usage_file, "r");
  if (!fp) {
    perror("Error opening file");
    exit(1);
  }

  // Parse the RAM usage file
  char line[256];
  int line_number = 0;
  while (fgets(line, 256, fp) != NULL) {
    line_number++;
    if (line_number == 2) {
      // Extract the used, free, and total RAM usage
      char *used_kb = strchr(line, "used:");
      char *free_kb = strchr(line, "free:");
      char *total_kb = strchr(line, "total:");

      if (used_kb && free_kb && total_kb) {
        ram_usage.used_kb = atoi(used_kb + 5);
        ram_usage.free_kb = atoi(free_kb + 5);
        ram_usage.total_kb = atoi(total_kb + 5);
      }
    }
  }

  fclose(fp);

  // Calculate the RAM utilization
  ram_usage.utilization = (ram_usage.used_kb * 100) / ram_usage.total_kb;

  // Print the RAM usage
  printf("RAM Usage:\n");
  printf("  Used KB: %d\n", ram_usage.used_kb);
  printf("  Free KB: %d\n", ram_usage.free_kb);
  printf("  Total KB: %d\n", ram_usage.total_kb);
  printf("  Utilization: %d%%\n", ram_usage.utilization);

  return 0;
}