//Code Llama-13B DATASET v1.0 Category: Compression algorithms ; Style: inquisitive
// Compression Algorithm Example Program
// Written in C

#include <stdio.h>
#include <string.h>

// Function to compress the input string
void compress(char* input, char* output) {
  int i, j, k;
  char temp[100];
  int count = 1;
  int len = strlen(input);

  for (i = 0; i < len; i++) {
    for (j = i + 1; j < len; j++) {
      if (input[i] == input[j]) {
        count++;
      } else {
        sprintf(temp, "%d%c", count, input[i]);
        strcat(output, temp);
        count = 1;
        break;
      }
    }
  }
}

// Function to decompress the input string
void decompress(char* input, char* output) {
  int i, j, k;
  char temp[100];
  int count = 1;
  int len = strlen(input);

  for (i = 0; i < len; i++) {
    for (j = i + 1; j < len; j++) {
      if (input[i] == input[j]) {
        count++;
      } else {
        sprintf(temp, "%d%c", count, input[i]);
        strcat(output, temp);
        count = 1;
        break;
      }
    }
  }
}

// Main function to test the compression and decompression functions
int main() {
  char input[] = "AAABBBCCCCCCCCDDDDDDDDDDDD";
  char output[100];

  compress(input, output);
  printf("Compressed string: %s\n", output);

  decompress(output, input);
  printf("Decompressed string: %s\n", input);

  return 0;
}