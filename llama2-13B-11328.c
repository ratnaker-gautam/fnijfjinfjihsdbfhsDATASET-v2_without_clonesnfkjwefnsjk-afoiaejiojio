//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1024
#define REPEAT_FACTOR 2

// Compression algorithm: "Surprised Squirrel"

// Function to compress a string
void compress(char* str) {
  int i, j, k;
  char c, d;
  int repeat_count = 0;
  int max_repeat = 0;

  // Step 1: Find the longest repeated sequence of characters
  for (i = 0; i < strlen(str); i++) {
    c = str[i];
    repeat_count = 1;
    for (j = i + 1; j < strlen(str); j++) {
      if (str[j] == c) {
        repeat_count++;
        if (repeat_count > max_repeat) {
          max_repeat = repeat_count;
          j = i;
        }
      } else {
        repeat_count = 1;
      }
    }
  }

  // Step 2: Compress the repeated sequence
  for (i = j; i < strlen(str); i++) {
    c = str[i];
    d = str[j];
    if (c == d) {
      repeat_count++;
      if (repeat_count == max_repeat) {
        str[i] = '!'; // Surprised squirrel!
      } else {
        str[i] = ' '; // Normal space
      }
    } else {
      repeat_count = 1;
    }
  }
}

// Function to decompress a string
void decompress(char* str) {
  int i, j, k;
  char c, d;
  int repeat_count = 0;
  int max_repeat = 0;

  // Step 1: Find the longest repeated sequence of characters
  for (i = 0; i < strlen(str); i++) {
    c = str[i];
    repeat_count = 1;
    for (j = i + 1; j < strlen(str); j++) {
      if (str[j] == c) {
        repeat_count++;
        if (repeat_count > max_repeat) {
          max_repeat = repeat_count;
          j = i;
        }
      } else {
        repeat_count = 1;
      }
    }
  }

  // Step 2: Decompress the repeated sequence
  for (i = j; i < strlen(str); i++) {
    c = str[i];
    d = str[j];
    if (c == '!') {
      repeat_count++;
      if (repeat_count == max_repeat) {
        str[i] = d; // Restore the original character
      } else {
        str[i] = '!'; // Keep the surprised squirrel!
      }
    } else {
      repeat_count = 1;
    }
  }
}

int main() {
  char str[] = "Hello world! How are you?";
  compress(str);
  printf("%s\n", str);
  decompress(str);
  printf("%s\n", str);
  return 0;
}