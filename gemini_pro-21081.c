//GEMINI-pro DATASET v1.0 Category: File handling ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open the file for reading
  FILE *file = fopen(argv[1], "r");
  if (file == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  // Read the file into a buffer
  char buffer[MAX_LINE_LENGTH];
  size_t buffer_size = 0;
  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    buffer_size += strlen(buffer);
  }

  // Close the file
  fclose(file);

  // Allocate memory for the entire file contents
  char *file_contents = malloc(buffer_size + 1);
  if (file_contents == NULL) {
    perror("malloc");
    return EXIT_FAILURE;
  }

  // Copy the file contents into the buffer
  file = fopen(argv[1], "r");
  if (file == NULL) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  size_t offset = 0;
  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    size_t length = strlen(buffer);
    memcpy(file_contents + offset, buffer, length);
    offset += length;
  }

  // Close the file
  fclose(file);

  // Null-terminate the file contents
  file_contents[offset] = '\0';

  // Print the file contents
  printf("%s", file_contents);

  // Free the memory allocated for the file contents
  free(file_contents);

  return EXIT_SUCCESS;
}