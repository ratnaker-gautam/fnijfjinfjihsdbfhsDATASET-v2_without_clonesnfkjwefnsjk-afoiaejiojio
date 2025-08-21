//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void compress(char **buffer, int *buffer_size) {
  int i = 0, j = 0, count = 0, previous_char = -1, current_char = -1;
  char **compressed_buffer = NULL;

  *buffer_size = 0;

  for (i = 0; i < *buffer_size; i++) {
    current_char = buffer[i];
    if (previous_char == current_char) {
      count++;
    } else {
      if (count > 0) {
        compressed_buffer = realloc(compressed_buffer, (*buffer_size) * 2);
        compressed_buffer[*buffer_size] = previous_char;
        compressed_buffer[*buffer_size + 1] = count;
        (*buffer_size)++;
      }
      previous_char = current_char;
      count = 1;
    }
  }

  if (count > 0) {
    compressed_buffer = realloc(compressed_buffer, (*buffer_size) * 2);
    compressed_buffer[*buffer_size] = previous_char;
    compressed_buffer[*buffer_size + 1] = count;
    (*buffer_size)++;
  }

  *buffer = compressed_buffer;
}

int main() {
  char *buffer = "AABBCCDDDAABB";
  int buffer_size = 12;

  compress(&buffer, &buffer_size);

  printf("Compressed buffer:\n");
  for (int i = 0; i < buffer_size; i++) {
    printf("%c ", buffer[i]);
  }

  printf("\nOriginal buffer size: %d", buffer_size);
  printf("\nCompressed buffer size: %d", buffer_size);

  return 0;
}