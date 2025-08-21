//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void compress(char **buffer, int *compressed_size, char **compressed_data) {
  int original_size = *compressed_size;
  *compressed_size = 0;

  for (int i = 0; i < original_size; i++) {
    int character_count = 0;
    for (int j = i; j < original_size && buffer[j] == buffer[i]; j++) {
      character_count++;
    }

    if (character_count > 1) {
      *compressed_size += 2;
      compressed_data = realloc(*compressed_data, (*compressed_size) * MAX_BUFFER_SIZE);
      compressed_data[*compressed_size - 1] = character_count - 1;
      compressed_data[*compressed_size - 2] = buffer[i];
    } else {
      *compressed_size++;
      compressed_data = realloc(*compressed_data, (*compressed_size) * MAX_BUFFER_SIZE);
      compressed_data[*compressed_size - 1] = buffer[i];
    }
  }

  *compressed_size = original_size;
}

int main() {
  char *buffer = "aabbbbcccccaa";
  int original_size = strlen(buffer);

  char **compressed_data = NULL;
  int compressed_size = 0;

  compress(&buffer, &compressed_size, &compressed_data);

  printf("Original size: %d\n", original_size);
  printf("Compressed size: %d\n", compressed_size);

  printf("Compressed data: ");
  for (int i = 0; i < compressed_size; i++) {
    printf("%c ", compressed_data[i]);
  }

  free(compressed_data);
  return 0;
}