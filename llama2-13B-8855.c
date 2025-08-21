//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: optimized
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define BINARY_MAX_LEN 1024
#define BINARY_CHAR '0'
#define BINARY_SPACE ' '

// Function to convert decimal to binary
void decimalToBinary(uint64_t decimal, char* binary) {
  uint64_t remainder = decimal;
  char* binary_ptr = binary;

  do {
    *binary_ptr++ = remainder % 2 ? BINARY_CHAR : BINARY_SPACE;
    remainder /= 2;
  } while (remainder);

  // Null-terminate the binary string
  *binary_ptr = '\0';
}

// Function to convert binary to decimal
uint64_t binaryToDecimal(char* binary) {
  uint64_t decimal = 0;
  char* binary_ptr = binary;

  while (*binary_ptr != '\0') {
    if (*binary_ptr == BINARY_CHAR) {
      decimal *= 2;
      decimal += *binary_ptr - '0';
    } else {
      decimal += *binary_ptr - ' ';
    }
    binary_ptr++;
  }

  return decimal;
}

int main() {
  uint64_t decimal;
  char binary[BINARY_MAX_LEN];

  // Example 1: Convert 5 to binary
  decimal = 5;
  decimalToBinary(decimal, binary);
  printf("Binary of 5: %s\n", binary);

  // Example 2: Convert binary to decimal
  decimal = binaryToDecimal(binary);
  printf("Decimal of %s: %lu\n", binary, decimal);

  return 0;
}