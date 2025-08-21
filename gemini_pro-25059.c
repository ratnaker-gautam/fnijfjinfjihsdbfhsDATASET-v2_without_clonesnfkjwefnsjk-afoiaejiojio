//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_SIZE 4096
#define CHECKSUM_SIZE 4

typedef unsigned long long uint64;

uint64 calculate_checksum(const void *data, size_t size) {
  uint64 checksum = 0;
  const uint64 *words = (const uint64 *)data;
  size_t num_words = size / sizeof(uint64);
  for (size_t i = 0; i < num_words; i++) {
    checksum += words[i];
  }
  return checksum;
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  FILE *file = fopen(argv[1], "rb");
  if (file == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  fseek(file, 0, SEEK_END);
  size_t file_size = ftell(file);
  fseek(file, 0, SEEK_SET);

  char *buffer = malloc(PAGE_SIZE);
  if (buffer == NULL) {
    perror("malloc");
    fclose(file);
    return EXIT_FAILURE;
  }

  uint64 checksum = 0;
  size_t bytes_read;
  while ((bytes_read = fread(buffer, 1, PAGE_SIZE, file)) > 0) {
    checksum += calculate_checksum(buffer, bytes_read);
  }

  if (ferror(file)) {
    perror("fread");
    fclose(file);
    free(buffer);
    return EXIT_FAILURE;
  }

  fclose(file);
  free(buffer);

  printf("Checksum: %llu\n", checksum);

  return EXIT_SUCCESS;
}