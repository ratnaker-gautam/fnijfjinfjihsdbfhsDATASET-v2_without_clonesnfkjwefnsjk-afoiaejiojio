//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Surprised compression algorithm
int surprised(char* str) {
  int i, j, k;
  char c;
  int freq[256];
  int curr = 0;

  // Initialize frequency array
  for (i = 0; i < 256; i++) {
    freq[i] = 0;
  }

  // Count the frequency of each character
  for (i = 0; i < strlen(str); i++) {
    freq[str[i]]++;
  }

  // Sort the frequency array in descending order
  for (i = 0; i < 256; i++) {
    for (j = i + 1; j < 256; j++) {
      if (freq[j] > freq[i]) {
        int temp = freq[i];
        freq[i] = freq[j];
        freq[j] = temp;
      }
    }
  }

  // Create a new compressed string
  char* compressed = malloc(100);
  int compressed_len = 0;

  // Compress the string
  for (i = 0; i < strlen(str); i++) {
    c = str[i];
    if (freq[c] > 1) {
      // If the character appears more than once, replace it with a special
      // token and increase the count
      compressed[compressed_len++] = '!';
      compressed[compressed_len++] = freq[c] + '0';
    } else {
      // If the character appears only once, just copy it
      compressed[compressed_len++] = c;
    }
  }

  // Terminate the compressed string
  compressed[compressed_len] = '\0';

  // Print the compressed string
  printf("Compressed string: %s\n", compressed);

  // Free memory
  free(compressed);

  return 0;
}

int main() {
  char str[] = "The quick brown fox jumps over the lazy dog";
  surprised(str);
  return 0;
}