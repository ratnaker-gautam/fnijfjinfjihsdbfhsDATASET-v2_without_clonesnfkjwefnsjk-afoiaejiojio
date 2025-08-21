//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: surprised
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_INPUT_SIZE 1024
#define MAX_NUMBER_OF_CONVERTIONS 100

// Function to convert binary to decimal
int binary_to_decimal(uint8_t num) {
  int decimal = 0;
  for (int i = 0; i < 8; i++) {
    decimal += (num & (1 << i)) ? (1 * pow(2, 7 - i)) : 0;
  }
  return decimal;
}

// Function to convert decimal to binary
int decimal_to_binary(int num) {
  uint8_t binary[8];
  for (int i = 0; i < 8; i++) {
    binary[i] = (num % 2) ? 1 : 0;
    num /= 2;
  }
  return binary[0];
}

int main() {
  uint8_t input[MAX_INPUT_SIZE];
  int num_conversions = 0;

  // Read input binary string from user
  printf("Enter a binary string: ");
  fgets(input, MAX_INPUT_SIZE, stdin);

  // Convert input binary string to decimal
  int decimal = 0;
  for (int i = 0; i < strlen(input); i++) {
    decimal += (input[i] - '0') * pow(2, i);
  }

  // Print decimal to binary conversion
  printf("Decimal: %d\n", decimal);

  // Convert decimal to binary
  uint8_t binary[8];
  for (int i = 0; i < 8; i++) {
    binary[i] = (decimal % 2) ? 1 : 0;
    decimal /= 2;
  }

  // Print binary to decimal conversion
  printf("Binary: %02x\n", binary[0]);

  // Loop through input binary string and perform conversions
  for (int i = 0; i < strlen(input); i++) {
    uint8_t current_char = input[i];
    if (current_char >= '0' && current_char <= '9') {
      // Convert current char to decimal
      int decimal_char = current_char - '0';
      // Convert decimal to binary
      uint8_t binary_char = decimal_to_binary(decimal_char);
      // Add binary char to output binary string
      binary[num_conversions++] = binary_char;
      // Update decimal value
      decimal = 0;
      for (int j = 0; j < 8; j++) {
        decimal += (binary_char & (1 << j)) ? (1 * pow(2, 7 - j)) : 0;
      }
    } else {
      // If char is not a digit, print error message
      printf("Error: Non-digit character found in input string!\n");
      break;
    }
  }

  // Print final binary string
  printf("Final Binary: %02x\n", binary[0]);

  return 0;
}