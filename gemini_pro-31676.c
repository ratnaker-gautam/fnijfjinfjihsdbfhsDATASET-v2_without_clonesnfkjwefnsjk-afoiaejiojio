//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint-gcc.h>
#include <stdbool.h>

// Define a structure to hold the metadata of a file.
typedef struct {
  char *name;
  char *value;
} Metadata;

// Define a function to read the metadata from a file.
Metadata *read_metadata(FILE *file) {
  // Allocate memory for the metadata.
  Metadata *metadata = malloc(sizeof(Metadata));
  if (metadata == NULL) {
    return NULL;
  }

  // Read the metadata from the file.
  char line[1024];
  while (fgets(line, sizeof(line), file) != NULL) {
    // Split the line into the name and value.
    char *name = strtok(line, ":");
    char *value = strtok(NULL, "\n");

    // Store the name and value in the metadata.
    metadata->name = malloc(strlen(name) + 1);
    metadata->value = malloc(strlen(value) + 1);
    strcpy(metadata->name, name);
    strcpy(metadata->value, value);
  }

  // Return the metadata.
  return metadata;
}

// Define a function to print the metadata of a file.
void print_metadata(Metadata *metadata) {
  // Print the metadata.
  printf("Metadata:\n");
  for (int i = 0; i < metadata->name; i++) {
    printf("  %s: %s\n", metadata->name[i], metadata->value[i]);
  }
}

// Define a function to free the memory allocated for the metadata.
void free_metadata(Metadata *metadata) {
  // Free the memory allocated for the name and value of each metadata entry.
  for (int i = 0; i < metadata->name; i++) {
    free(metadata->name[i]);
    free(metadata->value[i]);
  }

  // Free the memory allocated for the metadata.
  free(metadata);
}

// Define a function to main.
int main(int argc, char *argv[]) {
  // Check if the user has specified a file to read the metadata from.
  if (argc != 2) {
    printf("Usage: %s <file>\n", argv[0]);
    return 1;
  }

  // Open the file.
  FILE *file = fopen(argv[1], "r");
  if (file == NULL) {
    printf("Error opening file: %s\n", argv[1]);
    return 1;
  }

  // Read the metadata from the file.
  Metadata *metadata = read_metadata(file);
  if (metadata == NULL) {
    printf("Error reading metadata from file: %s\n", argv[1]);
    return 1;
  }

  // Print the metadata.
  print_metadata(metadata);

  // Free the memory allocated for the metadata.
  free_metadata(metadata);

  // Close the file.
  fclose(file);

  return 0;
}