//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: complex
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define BINARY_CONVERTER_MAX_INPUT_SIZE 1024
#define BINARY_CONVERTER_MAX_OUTPUT_SIZE 1024

// Function to convert binary to decimal
int binary_to_decimal(uint8_t *binary, int binary_len) {
  int decimal = 0;
  for (int i = 0; i < binary_len; i++) {
    decimal += (binary[i] - '0') * pow(2, binary_len - i - 1);
  }
  return decimal;
}

// Function to convert decimal to binary
int decimal_to_binary(int decimal, int *binary, int binary_len) {
  int i = 0;
  while (decimal != 0) {
    binary[i] = decimal % 2 + '0';
    decimal /= 2;
    i++;
  }
  return i;
}

int main() {
  uint8_t binary_input[BINARY_CONVERTER_MAX_INPUT_SIZE];
  int binary_input_len = 0;
  int decimal_output = 0;

  // Read binary input from user
  printf("Enter a binary number (max %d digits): ", BINARY_CONVERTER_MAX_INPUT_SIZE);
  fgets(binary_input, BINARY_CONVERTER_MAX_INPUT_SIZE, stdin);
  binary_input_len = strlen(binary_input);

  // Convert binary to decimal
  decimal_output = binary_to_decimal(binary_input, binary_input_len);

  // Print decimal output
  printf("Decimal equivalent of binary: %d\n", decimal_output);

  // Convert decimal to binary
  uint8_t binary_output[BINARY_CONVERTER_MAX_OUTPUT_SIZE];
  int binary_output_len = decimal_to_binary(decimal_output, binary_output, BINARY_CONVERTER_MAX_OUTPUT_SIZE);

  // Print binary output
  printf("Binary equivalent of decimal: %s\n", binary_output);

  return 0;
}