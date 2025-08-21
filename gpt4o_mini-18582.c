//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 256

// Function prototypes
void convertToHex(int decimalNumber);
void printHelpMessage();
int validateInput(char *input);

int main() {
    char input[MAX_INPUT_LENGTH];
    int decimalNumber;

    // Display help message
    printHelpMessage();

    while (1) {
        printf("Enter a decimal number (or type 'exit' to quit): ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        
        // Remove newline character from the end of input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        if (validateInput(input)) {
            decimalNumber = atoi(input);
            convertToHex(decimalNumber);
        } else {
            printf("Invalid input. Please enter a valid decimal number.\n");
        }
    }

    return 0;
}

// Function to convert decimal to hexadecimal
void convertToHex(int decimalNumber) {
    // Storing the hexadecimal result
    char hexString[9]; // For 32-bit integers including null terminator
    snprintf(hexString, sizeof(hexString), "%X", decimalNumber);
    
    printf("The hexadecimal representation of %d is: 0x%s\n", decimalNumber, hexString);
}

// Function to print help message
void printHelpMessage() {
    printf("Welcome to the Decimal to Hexadecimal Converter!\n");
    printf("This program will convert a decimal number into its hexadecimal representation.\n");
    printf("Instructions:\n");
    printf(" - Type a decimal number and hit Enter to convert it.\n");
    printf(" - Type 'exit' to end the program.\n");
}

// Function to validate that the input contains only digits
int validateInput(char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] < '0' || input[i] > '9') {
            return 0; // Not a valid number
        }
    }
    return 1; // Valid number
}