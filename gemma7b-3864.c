//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: genius
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char buffer[MAX_BUFFER_SIZE];
  char compressed_buffer[MAX_BUFFER_SIZE];
  int buffer_size = 0;
  int compressed_size = 0;

  // Read input from the user
  printf("Enter text: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  // Calculate the size of the input buffer
  buffer_size = strlen(buffer) + 1;

  // Compress the input buffer
  compress(buffer, compressed_buffer, buffer_size);

  // Calculate the size of the compressed buffer
  compressed_size = strlen(compressed_buffer) + 1;

  // Print the compressed data
  printf("Compressed text: ");
  puts(compressed_buffer);

  // Print the size of the compressed data
  printf("Compressed size: %d bytes\n", compressed_size);

  return 0;
}

int compress(char *buffer, char *compressed_buffer, int buffer_size) {
  int i = 0;
  int j = 0;
  char previous_character = '\0';
  int character_count = 0;

  // Iterate over the input buffer
  for (i = 0; i < buffer_size; i++) {
    // If the current character is the same as the previous character, increment the character count
    if (buffer[i] == previous_character) {
      character_count++;
    } else {
      // If the character count is greater than 1, write the character count followed by the previous character
      if (character_count > 1) {
        sprintf(compressed_buffer, "%d%c", character_count, previous_character);
        compressed_buffer[j++] = '\0';
      }

      // Write the current character to the compressed buffer
      compressed_buffer[j++] = buffer[i];

      // Reset the character count to 1
      character_count = 1;

      // Update the previous character
      previous_character = buffer[i];
    }
  }

  // If the character count is greater than 1 at the end of the input buffer, write the character count followed by the previous character
  if (character_count > 1) {
    sprintf(compressed_buffer, "%d%c", character_count, previous_character);
    compressed_buffer[j++] = '\0';
  }

  // Return the size of the compressed buffer
  return j;
}