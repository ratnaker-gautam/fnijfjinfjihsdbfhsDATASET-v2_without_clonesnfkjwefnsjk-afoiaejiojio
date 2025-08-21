//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define MAX_BITS 32 // Define the maximum bits for output

// Function prototypes
void decimalToBinary(int decimal, char *binary);
void printBinary(char *binary);
int getValidInput();

int main() {
    printf("=====================================\n");
    printf("       Decimal to Binary Converter   \n");
    printf("=====================================\n");

    int decimalNumber = getValidInput();
    char binaryRepresentation[MAX_BITS + 1]; // +1 for the null terminator

    decimalToBinary(decimalNumber, binaryRepresentation);
    printBinary(binaryRepresentation);

    return 0;
}

// Function to convert decimal to binary
void decimalToBinary(int decimal, char *binary) {
    int index = MAX_BITS - 1; // Start from the end of the array
    binary[index] = '\0';      // Null-terminate the binary string

    for (int i = index - 1; i >= 0; i--) {
        binary[i] = (decimal % 2) ? '1' : '0'; // Assign '1' or '0'
        decimal /= 2; // Divide decimal by 2
    }
}

// Function to print the binary representation
void printBinary(char *binary) {
    printf("Binary Representation: ");
    int leadingZeroes = 1; // Flag to skip leading zeros
    
    for (int i = 0; i < MAX_BITS; i++) {
        if (binary[i] == '1') {
            leadingZeroes = 0; // We've found a non-zero digit
        }
        
        // Only print if we have passed the leading zeros
        if (!leadingZeroes) {
            putchar(binary[i]);
        }
    }

    // If the number is zero, we need to explicitly print "0"
    if (leadingZeroes) {
        printf("0");
    }
    
    printf("\n");
}

// Function to get a valid integer input from the user
int getValidInput() {
    int number;
    char buffer[100];

    while (1) {
        printf("Enter a positive decimal integer: ");
        fgets(buffer, sizeof(buffer), stdin); // Read user input

        // Try to convert input string to an integer
        char *endptr;
        number = strtol(buffer, &endptr, 10);

        // Check for errors: empty input or invalid conversion
        if (endptr == buffer || *endptr != '\n') {
            printf("Invalid input. Please enter a valid positive integer.\n");
            continue;
        }

        // Check for a negative number
        if (number < 0) {
            printf("Please enter a positive integer only.\n");
            continue;
        }

        // Valid input received
        break;
    }

    return number;
}