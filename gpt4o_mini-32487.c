//GPT-4o-mini DATASET v1.0 Category: Binary Converter ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define MAX_BITS 32

// Function to convert a decimal number to a binary string
void decimalToBinary(int num, char *binaryStr) {
    // Initialize binaryStr to all '0's
    for (int i = 0; i < MAX_BITS; i++) {
        binaryStr[i] = '0';
    }
    binaryStr[MAX_BITS] = '\0'; // Null-terminate the string

    for (int i = MAX_BITS - 1; i >= 0 && num > 0; i--) {
        binaryStr[i] = (num % 2) ? '1' : '0'; // Set '1' or '0' based on remainder
        num /= 2; // Divide the number by 2
    }
}

// Function to get user input
int getUserInput() {
    int number;
    char input[50];

    printf("Enter a decimal integer (0 to quit): ");
    fgets(input, sizeof(input), stdin);
    number = atoi(input); // Convert string to integer

    return number;
}

// Function to display the result
void displayResult(int inputNumber, const char *binaryStr) {
    printf("Decimal: %d = Binary: %s\n", inputNumber, binaryStr);
}

// Main function
int main() {
    while (1) {
        int number = getUserInput();
        
        if (number == 0) {
            printf("Exiting the program. Goodbye!\n");
            break; // Exit the loop if user inputs 0
        }

        char binaryRepresentation[MAX_BITS + 1]; // +1 for null terminator
        decimalToBinary(number, binaryRepresentation);
        displayResult(number, binaryRepresentation);
    }
    
    return 0;
}