//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

void extract_metadata(char *filename) {
  FILE *fp;
  char buffer[MAX_BUFFER_SIZE];
  char key[MAX_BUFFER_SIZE];
  char value[MAX_BUFFER_SIZE];
  int i, j, k;

  fp = fopen(filename, "r");
  if (fp == NULL) {
    return;
  }

  // Skip comments and blank lines
  while (fgets(buffer, MAX_BUFFER_SIZE, fp) != NULL) {
    if (buffer[0] == '#' || buffer[0] == '\n') {
      continue;
    }
  }

  // Extract key-value pairs
  k = 0;
  while (fgets(buffer, MAX_BUFFER_SIZE, fp) != NULL) {
    i = 0;
    j = 0;
    key[0] = '\0';
    value[0] = '\0';

    // Find key-value pair
    while (buffer[i] != ':' && buffer[i] != '\n') {
      key[j] = buffer[i];
      i++;
      j++;
    }

    // Strip whitespace and trim key and value
    while (key[j] == ' ') {
      key[j] = '\0';
      j--;
    }

    while (value[k] != '\n' && value[k] != '\0') {
      value[k] = buffer[i];
      i++;
      k++;
    }

    // Print key-value pair
    printf("%s: %s\n", key, value);
  }

  fclose(fp);
}

int main() {
  extract_metadata("example.txt");
  return 0;
}