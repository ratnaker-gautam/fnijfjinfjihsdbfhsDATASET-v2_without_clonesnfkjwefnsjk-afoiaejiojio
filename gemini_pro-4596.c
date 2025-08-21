//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define METADATA_SIZE 1024

typedef struct {
  unsigned int size;
  unsigned char data[METADATA_SIZE];
} Metadata;

int main() {
  // Create a metadata object.
  Metadata metadata;
  metadata.size = 0;

  // Read the metadata from a file.
  FILE *file = fopen("metadata.bin", "rb");
  if (file == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  size_t bytes_read = fread(metadata.data, 1, METADATA_SIZE, file);
  if (bytes_read != METADATA_SIZE) {
    perror("Error reading file");
    fclose(file);
    return EXIT_FAILURE;
  }

  fclose(file);

  // Extract the metadata.
  unsigned int offset = 0;
  unsigned int version = metadata.data[offset++];
  unsigned int number_of_fields = metadata.data[offset++];

  // Print the metadata.
  printf("Version: %u\n", version);
  printf("Fields: %u\n", number_of_fields);

  for (unsigned int i = 0; i < number_of_fields; i++) {
    unsigned int field_id = metadata.data[offset++];
    unsigned int field_size = metadata.data[offset++];

    char *field_name = (char *) &metadata.data[offset];
    offset += field_size;

    printf("Field %u: %s\n", field_id, field_name);
  }

  return EXIT_SUCCESS;
}