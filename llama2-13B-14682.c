//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: retro
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 1024
#define REPEAT_THRESHOLD 3

// Function to compress a string
void compress_string(char *input, char *output) {
  int i, j, repeat;
  char c;

  // Initialize output buffer
  memset(output, 0, MAX_LENGTH);

  // Loop through input string
  for (i = 0; input[i] != '\0'; i++) {
    // Check for repeated characters
    repeat = 1;
    for (j = i + 1; j < i + REPEAT_THRESHOLD; j++) {
      if (input[j] != input[i]) {
        break;
      }
      repeat++;
    }

    // Compress repeated characters
    if (repeat >= REPEAT_THRESHOLD) {
      output[i] = '!';
      for (j = i + 1; j < i + repeat; j++) {
        output[j] = input[j] + (repeat - 1);
      }
      i += repeat - 1;
      repeat = 1;
    } else {
      output[i] = input[i];
    }
  }

  // Terminate output buffer
  output[i] = '\0';
}

// Example usage
int main() {
  char input[] = "Hello, world! How are you?";
  char output[MAX_LENGTH];

  compress_string(input, output);
  printf("Compressed string: %s\n", output);

  return 0;
}