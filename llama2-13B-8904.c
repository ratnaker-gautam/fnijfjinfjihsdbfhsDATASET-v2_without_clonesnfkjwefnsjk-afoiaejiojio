//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: excited
// 🔥 Compression Algorithms Extravaganza! 🔥

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 🔀 Compression Functions 🔀

// Simple compression function that replaces repeated characters with a single character
void compress(char *input) {
  int i, j, count;
  char c, repeat;

  for (i = 0; i < strlen(input); i++) {
    c = input[i];
    count = 1;

    for (j = i + 1; j < strlen(input); j++) {
      if (input[j] == c) {
        count++;
      } else {
        break;
      }
    }

    if (count > 1) {
      input[i] = '!'; // Replace with a single character
      for (j = i + 1; j < strlen(input); j++) {
        if (input[j] == c) {
          input[j] = '!';
        }
      }
      count--;
    }
  }
}

// 🔎 Decompression Function 🔎

void decompress(char *input) {
  int i, j, count;
  char c, repeat;

  for (i = 0; i < strlen(input); i++) {
    c = input[i];
    count = 1;

    if (c == '!') {
      count++;
      i++; // Skip over the repeated character

      for (j = i + 1; j < strlen(input); j++) {
        if (input[j] == c) {
          count--;
        } else {
          break;
        }
      }

      if (count > 0) {
        input[i] = c; // Restore the original character
        for (j = i + 1; j < strlen(input); j++) {
          if (input[j] == c) {
            input[j] = count; // Replace with the count of repeated characters
          }
        }
      }
    }
  }
}

// 🤔 Example Program 🤔

int main() {
  char input[] = "Hello World!";
  char output[50];

  // Compress the input string
  compress(input);

  // Print the compressed string
  printf("Compressed string: %s\n", input);

  // Decompress the input string
  decompress(input);

  // Print the decompressed string
  printf("Decompressed string: %s\n", output);

  return 0;
}