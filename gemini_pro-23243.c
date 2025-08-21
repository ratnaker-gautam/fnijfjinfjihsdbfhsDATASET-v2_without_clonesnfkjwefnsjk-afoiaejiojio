//GEMINI-pro DATASET v1.0 Category: Binary Converter ; Style: retro
#include <stdio.h>
#include <stdlib.h>

// Initialization with 8-bit binary values
unsigned char binaryString[8] = {0, 0, 0, 0, 0, 0, 0, 0};

// Function to convert binary to decimal
int binaryToDecimal(unsigned char* binary) {
  int decimal = 0;
  int multiplier = 1;
  for (int i = 7; i >= 0; i--) {
    decimal += binary[i] * multiplier;
    multiplier *= 2;
  }
  return decimal;
}

// Function to convert decimal to binary
void decimalToBinary(int decimal) {
  for (int i = 7; i >= 0; i--) {
    binaryString[i] = decimal % 2;
    decimal /= 2;
  }
}

// Function to print binary representation
void printBinary() {
  for (int i = 7; i >= 0; i--) {
    printf("%u", binaryString[i]);
  }
}

// Main function
int main() {
  char choice;

  // Welcome message
  printf("Welcome to the Retro Binary Converter!\n");

  // Loop to handle user input
  while (1) {
    // Get user choice
    printf("\n[D]ecimal to Binary | [B]inary to Decimal | [Q]uit: ");
    scanf(" %c", &choice);

    // Handle user choice
    switch (choice) {
      case 'D':
        // Get decimal input
        int decimal;
        printf("Enter a decimal number: ");
        scanf("%d", &decimal);

        // Convert decimal to binary
        decimalToBinary(decimal);

        // Print binary representation
        printf("Binary representation: ");
        printBinary();
        break;

      case 'B':
        // Get binary input
        printf("Enter an 8-bit binary number: ");
        scanf("%s", binaryString);

        // Convert binary to decimal
        int result = binaryToDecimal(binaryString);

        // Print decimal result
        printf("Decimal representation: %d\n", result);
        break;

      case 'Q':
        // Exit the program
        printf("Goodbye!\n");
        return 0;

      default:
        // Handle invalid input
        printf("Invalid choice. Please enter D, B, or Q.\n");
    }
  }

  return 0;
}