//LLAMA2-13B DATASET v1.0 Category: Binary Converter ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_INPUT_LENGTH 1024
#define MAX_NUMBER_OF_CONVERTIONS 10

// Function to convert a binary number to decimal
int binaryToDec(char binary[]) {
  int decimal = 0;
  int i = 0;

  while (binary[i] != '\0') {
    decimal += (binary[i] - '0') * pow(2, i);
    i++;
  }

  return decimal;
}

// Function to convert a decimal number to binary
int decToBinary(int decimal) {
  char binary[1024];
  int i = 0;

  while (decimal != 0) {
    binary[i] = decimal % 2 == 0 ? '0' : '1';
    decimal /= 2;
    i++;
  }

  return binary[0];
}

int main() {
  // Declare an array to store the binary numbers
  char binary[MAX_INPUT_LENGTH];

  // Declare a pointer to the current position in the array
  char *ptr = binary;

  // Declare a variable to store the number of conversions
  int numConversions = 0;

  // Ask the user for the first binary number
  printf("Enter a binary number (up to %d digits): ", MAX_INPUT_LENGTH);
  fgets(binary, MAX_INPUT_LENGTH, stdin);

  // Convert the binary number to decimal
  int decimal = binaryToDec(binary);

  // Print the decimal number
  printf("Decimal: %d\n", decimal);

  // Ask the user for another binary number (optional)
  if (numConversions < MAX_NUMBER_OF_CONVERTIONS) {
    printf("Enter another binary number (up to %d digits): ", MAX_INPUT_LENGTH);
    fgets(binary, MAX_INPUT_LENGTH, stdin);

    // Convert the binary number to decimal
    decimal = binaryToDec(binary);

    // Print the decimal number
    printf("Decimal: %d\n", decimal);

    numConversions++;
  }

  // Ask the user for a decimal number (optional)
  if (numConversions < MAX_NUMBER_OF_CONVERTIONS) {
    printf("Enter a decimal number (up to %d digits): ", MAX_INPUT_LENGTH);
    fgets(binary, MAX_INPUT_LENGTH, stdin);

    // Convert the decimal number to binary
    char *ptr = binary;
    *ptr = decToBinary(decimal);

    // Print the binary number
    printf("Binary: %s\n", binary);

    numConversions++;
  }

  return 0;
}