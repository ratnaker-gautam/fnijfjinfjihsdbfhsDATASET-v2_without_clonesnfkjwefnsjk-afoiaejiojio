//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: calm
// The "Calm Compression" Algorithm

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

void compression(char *input, char *output, int len) {
  int i, j, k;
  char c;
  char buffer[BUFFER_SIZE];

  // Step 1: Remove whitespace and punctuation
  for (i = 0; i < len; i++) {
    c = input[i];
    if (!isspace(c) && c != '.') {
      buffer[i] = c;
    }
  }

  // Step 2: Convert to lowercase
  for (i = 0; i < len; i++) {
    c = buffer[i];
    buffer[i] = tolower(c);
  }

  // Step 3: Remove repeated characters
  for (i = 0; i < len; i++) {
    c = buffer[i];
    if (i + 1 < len && buffer[i + 1] == c) {
      buffer[i] = '\0';
      i++;
    }
  }

  // Step 4: Compress with run-length encoding
  j = 0;
  for (i = 0; i < len; i++) {
    c = buffer[i];
    if (j == 0 || buffer[j - 1] != c) {
      buffer[j] = c;
      j++;
    }
  }

  // Step 5: Output the compressed string
  for (i = 0; i < j; i++) {
    output[i] = buffer[i];
  }

  // Step 6: Pad with null characters
  for (; i < len; i++) {
    output[i] = '\0';
  }
}

int main() {
  char input[] = "Hello World! How are you?";
  char output[BUFFER_SIZE];
  int len = strlen(input);

  compression(input, output, len);

  printf("Compressed string: %s\n", output);

  return 0;
}