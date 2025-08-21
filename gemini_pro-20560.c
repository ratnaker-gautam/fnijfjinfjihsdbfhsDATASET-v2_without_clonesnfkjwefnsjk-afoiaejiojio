//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: curious
#include <stdio.h>
#include <stdlib.h>

// Get the RAM usage of the current process
long get_ram_usage(void) {
  // Open the file /proc/self/stat
  FILE *fp = fopen("/proc/self/stat", "r");
  if (fp == NULL) {
    return -1;
  }

  // Read the 24th field of the file, which is the RAM usage in kilobytes
  long ram_usage;
  fscanf(fp, "%*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %ld", &ram_usage);

  // Close the file
  fclose(fp);

  // Convert the RAM usage from kilobytes to megabytes
  return ram_usage / 1024;
}

// Print the RAM usage of the current process
void print_ram_usage(void) {
  long ram_usage = get_ram_usage();
  if (ram_usage == -1) {
    printf("Error getting RAM usage\n");
  } else {
    printf("RAM usage: %ld MB\n", ram_usage);
  }
}

// Main function
int main(void) {
  // Print the RAM usage of the current process
  print_ram_usage();

  // Allocate some memory
  char *buffer = malloc(1024 * 1024);
  if (buffer == NULL) {
    printf("Error allocating memory\n");
    return EXIT_FAILURE;
  }

  // Fill the buffer with random data
  for (int i = 0; i < 1024 * 1024; i++) {
    buffer[i] = rand() % 256;
  }

  // Print the RAM usage of the current process
  print_ram_usage();

  // Free the memory
  free(buffer);

  // Print the RAM usage of the current process
  print_ram_usage();

  return EXIT_SUCCESS;
}