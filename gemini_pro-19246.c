//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: Ada Lovelace
// Ada Lovelace-Inspired C Compression Algorithm

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Input string to be compressed
char *input = "This is a sample string to be compressed.";

// Output buffer for compressed data
char *output;

// Compression function
char *compress(char *input, int input_length, int *output_length) {
  // Initialize compressed data buffer
  output = (char *) malloc(input_length + 1);

  // Initialize current output position
  int output_pos = 0;

  // Iterate over input string
  for (int i = 0; i < input_length; i++) {
    // Get current character
    char c = input[i];

    // Check if character is already in output buffer
    int found = 0;
    for (int j = 0; j < output_pos; j++) {
      if (output[j] == c) {
        found = 1;
        break;
      }
    }

    // If character not found, add it to output buffer
    if (!found) {
      output[output_pos++] = c;
    }

    // Encode character as a number (0-based index in output buffer)
    int character_index = 0;
    for (int j = 0; j < output_pos; j++) {
      if (output[j] == c) {
        character_index = j;
      }
    }

    // Write encoded character to output buffer as a pair of ASCII digits
    char digit1 = (character_index / 10) + '0';
    char digit2 = (character_index % 10) + '0';
    output[output_pos++] = digit1;
    output[output_pos++] = digit2;
  }

  // Set output length
  *output_length = output_pos;

  // Return compressed data
  return output;
}

// Decompression function
char *decompress(char *input, int input_length, int *output_length) {
  // Initialize decompressed data buffer
  char *output = (char *) malloc(input_length + 1);

  // Initialize current output position
  int output_pos = 0;

  // Iterate over input string
  for (int i = 0; i < input_length; i += 2) {
    // Get encoded character index
    int character_index = (input[i] - '0') * 10 + (input[i + 1] - '0');

    // Get character from output buffer
    char c = output[character_index];

    // Write character to output buffer
    output[output_pos++] = c;
  }

  // Set output length
  *output_length = output_pos;

  // Return decompressed data
  return output;
}

// Print compressed and decompressed data
void print_data(char *data, int length) {
  for (int i = 0; i < length; i++) {
    printf("%c", data[i]);
  }
  printf("\n");
}

int main() {
  // Get input string length
  int input_length = strlen(input);

  // Compress input string
  int output_length;
  char *compressed_data = compress(input, input_length, &output_length);

  // Print compressed data
  printf("Compressed data:\n");
  print_data(compressed_data, output_length);

  // Decompress compressed data
  char *decompressed_data = decompress(compressed_data, output_length, &output_length);

  // Print decompressed data
  printf("Decompressed data:\n");
  print_data(decompressed_data, output_length);

  // Free allocated memory
  free(compressed_data);
  free(decompressed_data);

  return 0;
}