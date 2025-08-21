//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void compress(char **buf, int *len) {
  int i, j, count = 0, previous = 0, current = 0, flag = 0;
  char **compressed = NULL;
  char temp[MAX_BUFFER_SIZE];

  // Allocate memory for compressed data
  compressed = malloc(sizeof(char *) * (*len));
  for (i = 0; i < *len; i++) {
    compressed[i] = malloc(sizeof(char) * MAX_BUFFER_SIZE);
  }

  // Iterate over the original buffer
  for (i = 0; i < *len; i++) {
    current = buf[i];

    // If current character is the same as previous character, increment count
    if (current == previous) {
      count++;
    } else {
      // If count is greater than 1, write count followed by previous character
      if (count > 1) {
        sprintf(temp, "%d", count);
        strcat(compressed[previous], temp);
        strcat(compressed[previous], ",");
      }

      // Write current character and reset count
      previous = current;
      count = 1;
    }
  }

  // Write the remaining character and its count
  if (count > 1) {
    sprintf(temp, "%d", count);
    strcat(compressed[previous], temp);
    strcat(compressed[previous], ",");
  }

  // Update the length of the compressed data
  *len = strlen(compressed[0]) + 1;

  // Free memory
  for (i = 0; i < *len; i++) {
    free(compressed[i]);
  }
  free(compressed);
}

int main() {
  char *buf = "aabbbbcccc";
  int len = strlen(buf);

  compress(&buf, &len);

  printf("Compressed data: %s\n", buf);

  printf("Compressed data length: %d\n", len);

  return 0;
}