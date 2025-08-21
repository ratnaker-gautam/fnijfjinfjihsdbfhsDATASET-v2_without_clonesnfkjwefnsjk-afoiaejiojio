//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_INPUT_LENGTH 256
#define MAX_OUTPUT_LENGTH 256

// Function to convert binary to decimal
int binary_to_decimal(char binary[MAX_INPUT_LENGTH]) {
  int decimal = 0;
  for (int i = 0; i < MAX_INPUT_LENGTH; i++) {
    decimal += (binary[i] - '0') * pow(2, i);
  }
  return decimal;
}

// Function to convert decimal to binary
int decimal_to_binary(int decimal) {
  char binary[MAX_OUTPUT_LENGTH];
  int i = 0;
  while (decimal != 0) {
    binary[i] = decimal % 2 + '0';
    decimal /= 2;
    i++;
  }
  return binary[0];
}

int main() {
  char binary_input[MAX_INPUT_LENGTH];
  int decimal_input;

  // Ask user for binary input
  printf("Enter a binary number (max %d digits): ", MAX_INPUT_LENGTH);
  fgets(binary_input, MAX_INPUT_LENGTH, stdin);

  // Convert binary to decimal
  decimal_input = binary_to_decimal(binary_input);

  // Print decimal input
  printf("Decimal input: %d\n", decimal_input);

  // Ask user for decimal output
  printf("Enter a decimal number (max %d digits): ", MAX_OUTPUT_LENGTH);
  int decimal_output;
  scanf("%d", &decimal_output);

  // Convert decimal to binary
  char binary_output[MAX_OUTPUT_LENGTH];
  binary_output[0] = decimal_to_binary(decimal_output);

  // Print binary output
  printf("Binary output: %s\n", binary_output);

  return 0;
}