//GEMINI-pro DATASET v1.0 Category: Binary Converter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

int main() {
  // Define the function to convert a binary number to its decimal equivalent
  int binary_to_decimal(char *binary) {
    int decimal = 0;
    int length = strlen(binary);

    // Iterate over the binary digits from right to left
    for (int i = 0; i < length; i++) {
      // Get the digit at the current position
      int digit = binary[i] - '0';

      // Multiply the digit by the corresponding power of 2
      int power = 1 << (length - 1 - i);
      decimal += digit * power;
    }

    // Return the decimal equivalent
    return decimal;
  }

  // Define the function to convert a decimal number to its binary equivalent
  char *decimal_to_binary(int decimal) {
    // Create a buffer to store the binary digits
    char *binary = malloc(33);
    int index = 0;

    // Iterate while the decimal number is greater than 0
    while (decimal > 0) {
      // Get the remainder when dividing the decimal number by 2
      int remainder = decimal % 2;

      // Convert the remainder to a character and store it in the buffer
      binary[index++] = (remainder + '0');

      // Divide the decimal number by 2
      decimal /= 2;
    }

    // Terminate the binary string with a null character
    binary[index] = '\0';

    // Reverse the binary string
    char *reversed_binary = malloc(33);
    int j = 0;
    for (int i = index - 1; i >= 0; i--) {
      reversed_binary[j++] = binary[i];
    }

    // Return the reversed binary string
    return reversed_binary;
  }

  // Get the binary number from the user
  char binary[33];
  printf("Enter a binary number: ");
  scanf("%s", binary);

  // Convert the binary number to its decimal equivalent
  int decimal = binary_to_decimal(binary);

  // Print the decimal equivalent
  printf("Decimal equivalent: %d\n", decimal);

  // Convert the decimal number to its binary equivalent
  char *result = decimal_to_binary(decimal);

  // Print the binary equivalent
  printf("Binary equivalent: %s\n", result);

  // Free the allocated memory
  free(result);

  return 0;
}