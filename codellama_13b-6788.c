//Code Llama-13B DATASET v1.0 Category: Compression algorithms ; Style: single-threaded
// Unique C Compression Algorithm

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

void compress(char *src, char *dst, int *dst_size) {
  int i, j;
  int src_size = strlen(src);
  int dst_index = 0;

  for (i = 0; i < src_size; i++) {
    if (src[i] == ' ') {
      dst[dst_index++] = ' ';
      continue;
    }

    int count = 1;
    for (j = i + 1; j < src_size; j++) {
      if (src[j] == src[i]) {
        count++;
      } else {
        break;
      }
    }

    if (count == 1) {
      dst[dst_index++] = src[i];
    } else {
      dst[dst_index++] = src[i];
      dst[dst_index++] = count + '0';
    }

    i = j - 1;
  }

  *dst_size = dst_index;
}

int main() {
  char src[BUFFER_SIZE] = "aaabbbcccdddeee";
  char dst[BUFFER_SIZE];
  int dst_size = 0;

  compress(src, dst, &dst_size);

  printf("Compressed string: %s\n", dst);

  return 0;
}