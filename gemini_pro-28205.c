//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Extract metadata from a file
int main(int argc, char *argv[]) {
  // Check if a file name was provided
  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Open the file
  FILE *file = fopen(argv[1], "rb");
  if (file == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  // Read the file header
  char header[1024];
  size_t header_size = fread(header, 1, 1024, file);
  if (header_size == 0) {
    printf("Error reading file header\n");
    fclose(file);
    return EXIT_FAILURE;
  }

  // Parse the metadata
  char *metadata_start = strstr(header, "<!-- metadata -->");
  if (metadata_start == NULL) {
    printf("No metadata found in file\n");
    fclose(file);
    return EXIT_FAILURE;
  }

  char *metadata_end = strstr(metadata_start, "<!-- /metadata -->");
  if (metadata_end == NULL) {
    printf("Error parsing metadata\n");
    fclose(file);
    return EXIT_FAILURE;
  }

  // Extract the metadata
  char *metadata = strndup(metadata_start + strlen("<!-- metadata -->"), metadata_end - metadata_start - strlen("<!-- /metadata -->"));
  if (metadata == NULL) {
    perror("Error allocating memory for metadata");
    fclose(file);
    return EXIT_FAILURE;
  }

  // Print the metadata
  printf("%s\n", metadata);

  // Free the memory
  free(metadata);

  // Close the file
  fclose(file);

  return EXIT_SUCCESS;
}