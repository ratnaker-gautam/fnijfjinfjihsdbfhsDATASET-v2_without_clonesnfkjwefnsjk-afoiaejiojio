//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

char *compress(char *input) {
  int count = 1;
  char *output = malloc(MAX_SIZE);
  int output_index = 0;

  for (int i = 0; i < strlen(input); i++) {
    if (input[i] == input[i + 1]) {
      count++;
    } else {
      output[output_index++] = input[i];
      output[output_index++] = '0' + count;
      count = 1;
    }
  }

  output[output_index] = '\0';
  return output;
}

char *decompress(char *input) {
  int repeat = 0;
  char *output = malloc(MAX_SIZE);
  int output_index = 0;

  for (int i = 0; i < strlen(input); i++) {
    if (input[i] >= '0' && input[i] <= '9') {
      repeat = input[i] - '0';
    } else {
      for (int j = 0; j < repeat; j++) {
        output[output_index++] = input[i];
      }
      repeat = 0;
    }
  }

  output[output_index] = '\0';
  return output;
}

int main() {
  char *input = "AAABBBCCCDDEEEFFF";
  char *compressed = compress(input);
  char *decompressed = decompress(compressed);

  printf("Input: %s\n", input);
  printf("Compressed: %s\n", compressed);
  printf("Decompressed: %s\n", decompressed);

  return 0;
}