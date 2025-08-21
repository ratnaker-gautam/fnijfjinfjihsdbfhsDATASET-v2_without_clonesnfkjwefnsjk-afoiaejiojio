//GEMINI-pro DATASET v1.0 Category: CPU usage monitor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
  // Get the current CPU usage.
  FILE *fp = fopen("/proc/stat", "r");
  if (fp == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  char line[1024];
  if (fgets(line, sizeof(line), fp) == NULL) {
    perror("fgets");
    fclose(fp);
    return EXIT_FAILURE;
  }

  fclose(fp);

  // Parse the CPU usage from the line.
  char *fields[11];
  int num_fields = 0;
  char *field = strtok(line, " ");
  while (field != NULL) {
    fields[num_fields++] = field;
    field = strtok(NULL, " ");
  }

  if (num_fields < 11) {
    fprintf(stderr, "Error: unexpected number of fields in /proc/stat\n");
    return EXIT_FAILURE;
  }

  // Calculate the CPU usage.
  unsigned long long total_time = 0;
  for (int i = 1; i < 11; i++) {
    total_time += strtoull(fields[i], NULL, 10);
  }

  unsigned long long idle_time = strtoull(fields[4], NULL, 10);

  double cpu_usage = (1.0 - (double)idle_time / (double)total_time) * 100.0;

  // Print the CPU usage.
  printf("CPU usage: %.2f%%\n", cpu_usage);

  return EXIT_SUCCESS;
}