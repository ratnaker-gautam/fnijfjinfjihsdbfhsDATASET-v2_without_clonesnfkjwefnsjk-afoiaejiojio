//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024
#define BINARY_PREFIX "0b"

// Function to convert a decimal number to binary
void decimalToBinary(int dec, char* buffer) {
  int i = 0;
  while (dec != 0) {
    buffer[i++] = dec % 2 == 0 ? '0' : '1';
    dec /= 2;
  }
  buffer[i] = '\0';
}

// Function to convert a binary number to decimal
int binaryToDecimal(char* binary) {
  int dec = 0;
  for (int i = 0; binary[i] != '\0'; i++) {
    if (binary[i] == '1') {
      dec *= 2;
      dec += (int)pow(2, i);
    }
  }
  return dec;
}

int main() {
  // Initialize variables
  char binary[MAX_BUFFER_SIZE];
  int dec = 123;

  // Convert decimal to binary
  decimalToBinary(dec, binary);
  printf("Decimal: %d\n", dec);
  printf("Binary: %s\n", binary);

  // Convert binary to decimal
  int decimal = binaryToDecimal(binary);
  printf("Binary: %s\n", binary);
  printf("Decimal: %d\n", decimal);

  // Get user input
  printf("Enter a decimal number: ");
  scanf("%d", &dec);

  // Convert decimal to binary
  decimalToBinary(dec, binary);
  printf("Decimal: %d\n", dec);
  printf("Binary: %s\n", binary);

  // Convert binary to decimal
  decimal = binaryToDecimal(binary);
  printf("Binary: %s\n", binary);
  printf("Decimal: %d\n", decimal);

  return 0;
}