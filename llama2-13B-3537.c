//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: detailed
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

// Define the maximum number of bytes to convert
#define MAX_BYTES 1024

// Define the number of bits per byte
#define BITS_PER_BYTE 8

// Define the number of bytes in the input buffer
#define INPUT_BUFFER_SIZE 1024

// Define the number of bytes in the output buffer
#define OUTPUT_BUFFER_SIZE 1024

// Function to convert binary to text
void binary_to_text(uint8_t *input, uint16_t input_size, char *output, uint16_t output_size) {
  uint16_t i, j;
  for (i = 0; i < input_size; i++) {
    for (j = 0; j < BITS_PER_BYTE; j++) {
      if (input[i] & (1 << j)) {
        output[i * BITS_PER_BYTE + j] = '1';
      } else {
        output[i * BITS_PER_BYTE + j] = '0';
      }
    }
  }
}

// Function to convert text to binary
void text_to_binary(char *input, uint16_t input_size, uint8_t *output, uint16_t output_size) {
  uint16_t i, j;
  for (i = 0; i < input_size; i++) {
    for (j = 0; j < BITS_PER_BYTE; j++) {
      if (input[i] == '1') {
        output[i * BITS_PER_BYTE + j] = 1;
      } else {
        output[i * BITS_PER_BYTE + j] = 0;
      }
    }
  }
}

int main() {
  uint8_t input_buffer[INPUT_BUFFER_SIZE];
  uint16_t input_size = 0;
  char output_buffer[OUTPUT_BUFFER_SIZE];
  uint16_t output_size = 0;

  // Read input from standard input
  while (fread(input_buffer, 1, 1, stdin) > 0) {
    input_size++;
  }

  // Convert binary to text
  binary_to_text(input_buffer, input_size, output_buffer, OUTPUT_BUFFER_SIZE);

  // Print the text representation of the binary data
  printf("%s\n", output_buffer);

  // Read input from standard input again
  while (fread(input_buffer, 1, 1, stdin) > 0) {
    input_size++;
  }

  // Convert text to binary
  text_to_binary(output_buffer, output_size, input_buffer, INPUT_BUFFER_SIZE);

  // Print the binary representation of the text data
  printf("%s\n", input_buffer);

  return 0;
}