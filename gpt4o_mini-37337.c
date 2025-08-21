//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 20

// Function Declarations
void displayInstructions();
void convertToHexadecimal(char *decimalString);
int isValidDecimal(char *input);

// Main Function
int main() {
    char decimalInput[MAX_INPUT_LENGTH];

    displayInstructions();

    printf("Enter a decimal number to convert (up to %d digits): ", MAX_INPUT_LENGTH - 1);
    fgets(decimalInput, MAX_INPUT_LENGTH, stdin);

    // Remove newline character if present
    decimalInput[strcspn(decimalInput, "\n")] = 0;

    // Validate input
    if (isValidDecimal(decimalInput)) {
        convertToHexadecimal(decimalInput);
    } else {
        printf("Invalid input. Please enter a valid decimal number.\n");
    }

    return 0;
}

// Function to display instructions
void displayInstructions() {
    printf("=== Hexadecimal Converter ===\n");
    printf("This program converts decimal numbers to their hexadecimal equivalents.\n");
    printf("You will be prompted to enter a decimal number (up to %d digits).\n", MAX_INPUT_LENGTH - 1);
    printf("The program will then display the hexadecimal representation of that number.\n\n");
}

// Function to convert decimal to hexadecimal
void convertToHexadecimal(char *decimalString) {
    long decimalNumber = strtol(decimalString, NULL, 10); // Convert string to long
    char hexString[20]; // To store the hexadecimal representation
    int index = 0;

    // Special case for zero
    if (decimalNumber == 0) {
        printf("The hexadecimal representation of %ld is: 0x0\n", decimalNumber);
        return;
    }

    // Create hexadecimal representation
    while (decimalNumber > 0) {
        int remainder = decimalNumber % 16;
        if (remainder < 10) {
            hexString[index++] = remainder + '0'; // Convert to corresponding char
        } else {
            hexString[index++] = (remainder - 10) + 'A'; // Convert to corresponding A-F char
        }
        decimalNumber /= 16;
    }

    // Null terminate the string
    hexString[index] = '\0';

    // Reverse the string to get the correct representation
    printf("The hexadecimal representation of %s is: 0x", decimalString);
    for (int i = index - 1; i >= 0; i--) {
        putchar(hexString[i]);
    }
    putchar('\n');
}

// Function to validate the decimal input
int isValidDecimal(char *input) {
    // Check if the input is a valid decimal number
    if (strlen(input) == 0 || (input[0] == '-' && strlen(input) == 1)) {
        return 0; // Empty input or just a negative sign is invalid
    }

    // Allow optional leading '-' for negative numbers
    for (int i = (input[0] == '-' ? 1 : 0); i < strlen(input); i++) {
        if (input[i] < '0' || input[i] > '9') {
            return 0; // Invalid character found
        }
    }
    
    // Convert to long to check for overflow
    char *endptr;
    strtol(input, &endptr, 10);
    if (*endptr != '\0') {
        return 0; // If there's any leftover (non-numeric characters)
    }

    return 1; // All checks passed
}