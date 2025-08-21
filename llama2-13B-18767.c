//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Declare global variables
int numBits = 0;
int numBytes = 0;
char *binaryString = NULL;

// Function to convert a decimal number to binary
void decimalToBinary(int num) {
  int i = 0;
  char bit = 0;

  // Loop through each digit of the number
  while (num != 0) {
    // Check if the digit is 1 or less than 1
    if (num % 2 == 0) {
      // If the digit is 0, set the bit to 0
      bit = 0;
    } else {
      // If the digit is 1, set the bit to 1
      bit = 1;
    }

    // Shift the bit to the left by one position
    num /= 2;

    // Increment the number of bits
    i++;

    // If the number of bits is greater than or equal to the number of bytes,
    // break out of the loop
    if (i >= numBytes) break;

    // Add the bit to the binary string
    binaryString[numBytes * 8 + i - 1] = bit;
  }

  // If the number is negative, add a minus sign to the binary string
  if (num < 0) binaryString[0] = '-';
}

// Function to convert a binary string to decimal
int binaryToDecimal(char *binaryString) {
  int num = 0;
  int i = 0;

  // Loop through each byte of the binary string
  for (i = 0; i < numBytes; i++) {
    // Get the bit at the current position
    int bit = binaryString[i * 8 + numBits - 1];

    // Add the bit to the number
    num = (num * 2) + (bit - '0');

    // Increment the number of bits
    numBits++;

    // If the number of bits is greater than or equal to the number of bytes,
    // break out of the loop
    if (numBits >= numBytes) break;
  }

  // If the number is negative, subtract the minimum value of the type
  return (num < 0) ? (int)((long long)num + 1) : num;
}

int main() {
  // Declare variables to store the number and binary string
  int num = 123;
  char binaryString[32];

  // Convert the number to binary
  decimalToBinary(num);

  // Print the binary string
  printf("Binary: %s\n", binaryString);

  // Convert the binary string to decimal
  int dec = binaryToDecimal(binaryString);

  // Print the decimal number
  printf("Decimal: %d\n", dec);

  return 0;
}