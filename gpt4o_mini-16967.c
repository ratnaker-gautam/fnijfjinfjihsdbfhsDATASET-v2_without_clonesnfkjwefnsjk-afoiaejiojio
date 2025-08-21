//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUMBER_SIZE 32

// Function prototypes
void decimalToBinary(int decimal, char *binary);
void printBinaryRepresentation(const char *binary);
int isValidDecimalInput(const char *input);

int main() {
    char input[MAX_NUMBER_SIZE];
    char binary[MAX_NUMBER_SIZE];
    int decimal;

    // Introduction message
    printf("Welcome to the Decimal to Binary Converter!\n");
    printf("Please enter a decimal number (between 0 and 255): ");
    
    // Get user input
    fgets(input, MAX_NUMBER_SIZE, stdin);

    // Validate input
    if (!isValidDecimalInput(input)) {
        printf("Invalid input! Please enter a valid decimal number.\n");
        return 1;
    }

    // Convert string input to an integer
    decimal = atoi(input);

    // Check range
    if (decimal < 0 || decimal > 255) {
        printf("Please enter a number between 0 and 255.\n");
        return 1;
    }

    // Convert decimal to binary
    decimalToBinary(decimal, binary);

    // Print the binary representation
    printBinaryRepresentation(binary);

    return 0;
}

// Function to convert decimal to binary
void decimalToBinary(int decimal, char *binary) {
    // Reset the binary string
    memset(binary, '0', MAX_NUMBER_SIZE);
    binary[MAX_NUMBER_SIZE - 1] = '\0'; // Null-terminate the string

    int index = MAX_NUMBER_SIZE - 2; // Start from second last index

    // Convert decimal to binary
    while (decimal > 0 && index >= 0) {
        binary[index--] = (decimal % 2) + '0'; // Store '0' or '1'
        decimal /= 2; // Divide by 2 to shift right
    }
}

// Function to print the binary representation
void printBinaryRepresentation(const char *binary) {
    printf("Binary representation: %s\n", binary);
}

// Function to validate decimal input
int isValidDecimalInput(const char *input) {
    // Check for empty input
    if (strlen(input) == 0 || (input[0] == '\n')) {
        return 0;
    }

    // Check for non-digit characters
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] < '0' || input[i] > '9') {
            // Check if it is a newline character
            if (input[i] != '\n') {
                return 0; // Invalid character found
            }
        }
    }
    
    return 1; // Input is valid
}