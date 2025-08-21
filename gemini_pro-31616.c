//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <time.h>

// Function to dynamically allocate and fill a buffer with random data
void fill_buffer(char* buffer, size_t size) {
  for (size_t i = 0; i < size; i++) {
    buffer[i] = (char)(rand() % 256);
  }
}

// Function to print the current RAM usage
void print_ram_usage() {
  struct rusage usage;
  getrusage(RUSAGE_SELF, &usage);
  printf("Current RAM usage: %ld KB\n", usage.ru_maxrss);
}

int main() {
  // Initialize random number generator
  srand((unsigned int)time(NULL));

  // Allocate a buffer of 10 MB
  char* buffer = malloc(10 * 1024 * 1024);
  if (buffer == NULL) {
    perror("malloc");
    return EXIT_FAILURE;
  }

  // Fill the buffer with random data
  fill_buffer(buffer, 10 * 1024 * 1024);

  // Print the initial RAM usage
  printf("Initial RAM usage: ");
  print_ram_usage();

  // Allocate a second buffer of 5 MB
  char* buffer2 = malloc(5 * 1024 * 1024);
  if (buffer2 == NULL) {
    perror("malloc");
    free(buffer);
    return EXIT_FAILURE;
  }

  // Fill the second buffer with random data
  fill_buffer(buffer2, 5 * 1024 * 1024);

  // Print the current RAM usage
  printf("Current RAM usage after allocating second buffer: ");
  print_ram_usage();

  // Free the second buffer
  free(buffer2);

  // Print the current RAM usage after freeing the second buffer
  printf("Current RAM usage after freeing second buffer: ");
  print_ram_usage();

  // Free the first buffer
  free(buffer);

  // Print the final RAM usage
  printf("Final RAM usage: ");
  print_ram_usage();

  return EXIT_SUCCESS;
}