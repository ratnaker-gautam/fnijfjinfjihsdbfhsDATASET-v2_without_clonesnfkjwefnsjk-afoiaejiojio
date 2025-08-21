//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024
#define REPEAT_THRESHOLD 3

// Compression function
void compress(char *input, int length, char *output) {
  int i, j, repeat;
  char current, previous;
  int repeat_count = 0;

  // Step 1: Find repeats
  for (i = 0; i < length; i++) {
    current = input[i];
    if (i > 0) {
      previous = input[i - 1];
      if (current == previous) {
        repeat_count++;
        if (repeat_count >= REPEAT_THRESHOLD) {
          // Repeat sequence found!
          for (j = 0; j < repeat_count; j++) {
            output[j] = current;
          }
          repeat_count = 0;
        }
      } else {
        repeat_count = 0;
      }
    }
  }

  // Step 2: Compress remaining characters
  for (i = 0; i < length; i++) {
    if (i >= repeat_count) {
      output[i - repeat_count] = input[i];
    }
  }
}

// Decompression function
void decompress(char *compressed, int length, char *output) {
  int i, j, repeat;
  char current, previous;
  int repeat_count = 0;

  // Step 1: Find repeats
  for (i = 0; i < length; i++) {
    current = compressed[i];
    if (i > 0) {
      previous = compressed[i - 1];
      if (current == previous) {
        repeat_count++;
        if (repeat_count >= REPEAT_THRESHOLD) {
          // Repeat sequence found!
          for (j = 0; j < repeat_count; j++) {
            output[j] = current;
          }
          repeat_count = 0;
        }
      } else {
        repeat_count = 0;
      }
    }
  }

  // Step 2: Decompress remaining characters
  for (i = 0; i < length; i++) {
    if (i >= repeat_count) {
      output[i] = compressed[i];
    }
  }
}

int main() {
  char input[] = "Hello World!";
  char compressed[MAX_LENGTH];
  char output[MAX_LENGTH];

  // Compress the input
  compress(input, strlen(input), compressed);

  // Decompress the compressed data
  decompress(compressed, strlen(compressed), output);

  // Print the original and decompressed strings
  printf("Original: %s\n", input);
  printf("Decompressed: %s\n", output);

  return 0;
}