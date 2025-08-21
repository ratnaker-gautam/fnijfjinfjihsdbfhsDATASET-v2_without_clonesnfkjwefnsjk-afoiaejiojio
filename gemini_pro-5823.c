//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_METADATA_SIZE 1024

struct metadata {
  char *key;
  char *value;
};

struct metadata *extract_metadata(char *file_path) {
  FILE *file = fopen(file_path, "r");
  if (file == NULL) {
    return NULL;
  }

  struct metadata *metadata = malloc(sizeof(struct metadata) * MAX_METADATA_SIZE);
  if (metadata == NULL) {
    fclose(file);
    return NULL;
  }

  int metadata_count = 0;
  char line[1024];
  while (fgets(line, sizeof(line), file) != NULL) {
    char *key = strtok(line, ":");
    if (key == NULL) {
      continue;
    }

    char *value = strtok(NULL, "\n");
    if (value == NULL) {
      continue;
    }

    metadata[metadata_count].key = strdup(key);
    metadata[metadata_count].value = strdup(value);
    metadata_count++;
  }

  fclose(file);

  return metadata;
}

void print_metadata(struct metadata *metadata, int metadata_count) {
  for (int i = 0; i < metadata_count; i++) {
    printf("%s: %s\n", metadata[i].key, metadata[i].value);
  }
}

int main(int argc, char **argv) {
  if (argc != 2) {
    printf("Usage: %s <file_path>\n", argv[0]);
    return 1;
  }

  struct metadata *metadata = extract_metadata(argv[1]);
  if (metadata == NULL) {
    printf("Could not extract metadata from file.\n");
    return 1;
  }

  int metadata_count = 0;
  while (metadata[metadata_count].key != NULL) {
    metadata_count++;
  }

  print_metadata(metadata, metadata_count);

  for (int i = 0; i < metadata_count; i++) {
    free(metadata[i].key);
    free(metadata[i].value);
  }

  free(metadata);

  return 0;
}