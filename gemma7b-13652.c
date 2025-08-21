//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 4096

typedef struct CMetadatum {
  char *name;
  char *value;
  struct CMetadatum *next;
} CMetadatum;

CMetadatum *extractMeta(char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    return NULL;
  }

  CMetadatum *head = NULL;
  char buffer[MAX_BUFFER_SIZE];
  size_t read_size;

  while ((read_size = fread(buffer, 1, MAX_BUFFER_SIZE, fp)) > 0) {
    char *line = strstr(buffer, "Metadata:");
    if (line) {
      char *name = strstr(line, "Name:");
      char *value = strstr(line, "Value:");

      if (name && value) {
        CMetadatum *new_meta = malloc(sizeof(CMetadatum));
        new_meta->name = strdup(name + 5);
        new_meta->value = strdup(value + 6);
        new_meta->next = head;
        head = new_meta;
      }
    }
  }

  fclose(fp);
  return head;
}

int main() {
  CMetadatum *meta = extractMeta("my_file.txt");

  if (meta) {
    for (CMetadatum *current = meta; current; current = current->next) {
      printf("%s: %s\n", current->name, current->value);
    }
  }

  return 0;
}