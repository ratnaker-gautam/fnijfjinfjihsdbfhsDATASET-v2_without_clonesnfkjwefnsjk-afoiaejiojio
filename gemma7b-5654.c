//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct MetadataEntry {
  char *name;
  char *value;
} MetadataEntry;

void extractMetadata(char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    return;
  }

  char buffer[MAX_BUFFER_SIZE];
  size_t read_size = fread(buffer, 1, MAX_BUFFER_SIZE, fp);

  fclose(fp);

  char *metadata_start = strstr(buffer, "Metadata:");
  if (metadata_start == NULL) {
    return;
  }

  char *entry_start = strstr(metadata_start, "Entries:");
  if (entry_start == NULL) {
    return;
  }

  char *entry_end = strstr(entry_start, "}");

  MetadataEntry *entries = malloc(sizeof(MetadataEntry) * 10);
  int i = 0;
  while (entry_start && entry_end) {
    entries[i].name = strdup(strtok(entry_start, ":"));
    entries[i].value = strdup(strtok(NULL, ":"));
    i++;
    entry_start = strstr(entry_end, "Entries:");
    entry_end = strstr(entry_start, "}");
  }

  for (i = 0; i < i; i++) {
    printf("%s: %s\n", entries[i].name, entries[i].value);
  }

  free(entries);
}

int main() {
  extractMetadata("my_file.txt");
  return 0;
}