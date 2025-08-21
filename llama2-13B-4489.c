//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: excited
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024
#define MEGA_COMPRESS 10

void compress(char *buffer, int size) {
  int i, j, k;
  int remaining = size;
  char *p;

  // MEGA-COMPRESS MODE
  for (i = 0; i < MEGA_COMPRESS; i++) {
    p = buffer;
    for (j = 0; j < remaining; j++) {
      if (p[j] == 'a' || p[j] == 'e' || p[j] == 'i' || p[j] == 'o' || p[j] == 'u') {
        k = p[j] - 'a' + 'A';
        p[j] = k;
      }
    }
    remaining -= j;
    buffer += j;
  }
}

int main() {
  char buffer[MAX_BUFFER_SIZE];
  int size = strlen(buffer);

  // COMPRESS THE BUFFER
  compress(buffer, size);

  // DECOMPRESS THE BUFFER
  char decompressed[MAX_BUFFER_SIZE];
  int decompressed_size = decompress(buffer, size, decompressed);

  printf("Original buffer: %s\n", buffer);
  printf("Compressed buffer: %s\n", buffer);
  printf("Decompressed buffer: %s\n", decompressed);

  return 0;
}

int decompress(char *buffer, int size, char *decompressed) {
  int i, j, k;
  int remaining = size;
  char *p;

  // MEGA-DECOMPRESS MODE
  for (i = 0; i < MEGA_COMPRESS; i++) {
    p = buffer;
    for (j = 0; j < remaining; j++) {
      if (p[j] == 'A' || p[j] == 'a') {
        k = p[j] - 'A' + 'a';
        p[j] = k;
      }
    }
    remaining -= j;
    buffer += j;
  }

  return remaining;
}