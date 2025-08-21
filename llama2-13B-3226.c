//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: scientific
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

// Define the number of bits per digit
#define BITS_PER_DIGIT 4

// Define the maximum value that can be represented
#define MAX_VALUE (1 << BITS_PER_DIGIT) - 1

// Define a function to convert a binary string to a decimal number
int binary_to_decimal(const char *binary) {
  int result = 0;
  for (int i = 0; binary[i] != '\0'; i++) {
    result *= 2;
    result += (binary[i] - '0') << (i * BITS_PER_DIGIT);
  }
  return result;
}

// Define a function to convert a decimal number to a binary string
void decimal_to_binary(int decimal, char *binary) {
  int i = 0;
  while (decimal != 0) {
    binary[i++] = decimal % 2 == 0 ? '0' : '1';
    decimal /= 2;
  }
  binary[i] = '\0';
}

int main() {
  // Test cases
  int test_cases[] = {
    -1,
    0,
    1,
    2,
    3,
    4,
    5,
    6,
    7,
    8,
    9,
    MAX_VALUE,
  };
  char binary[10];
  for (int i = 0; i < sizeof(test_cases) / sizeof(test_cases[0]); i++) {
    // Convert decimal to binary
    decimal_to_binary(test_cases[i], binary);
    printf("Test case %d: %d (%s)\n", i, test_cases[i], binary);

    // Convert binary to decimal
    int decimal = binary_to_decimal(binary);
    printf("Test case %d: %d (%s)\n", i, decimal, binary);

    // Check if the results are correct
    if (decimal != test_cases[i]) {
      printf("Test case %d failed: expected %d, got %d\n", i, test_cases[i], decimal);
      return 1;
    }
  }
  return 0;
}