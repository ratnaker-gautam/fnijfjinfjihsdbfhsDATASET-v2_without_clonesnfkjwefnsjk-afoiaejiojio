//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void displayMenu();
void convertToHex(int decimal);
int isValidDecimal(char *input);
int decimalToHexString(int decimal, char *hexString, size_t size);

int main() {
    char input[100];
    int decimal;

    printf("Welcome to the Hexadecimal Converter!\n");
    printf("Inspired by Shannon's Information Theory.\n");

    while (1) {
        displayMenu();
        printf("Enter a decimal number to convert (or 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character
        input[strcspn(input, "\n")] = 0;

        // Check if the user wants to exit
        if (strcasecmp(input, "exit") == 0) {
            printf("Exiting the program. Thank you!\n");
            break;
        }

        // Validate the decimal input
        if (isValidDecimal(input)) {
            decimal = atoi(input);
            convertToHex(decimal);
        } else {
            printf("Invalid input! Please enter a valid decimal number or 'exit' to quit.\n");
        }
    }

    return 0;
}

// Function to display the menu
void displayMenu() {
    printf("\n--- Hexadecimal Converter Menu ---\n");
    printf("1. Convert Decimal to Hexadecimal\n");
    printf("2. Exit\n");
}

// Function to convert decimal to hexadecimal
void convertToHex(int decimal) {
    char hexString[20];
    if (decimalToHexString(decimal, hexString, sizeof(hexString))) {
        printf("Decimal: %d\nHexadecimal: %s\n", decimal, hexString);
    } else {
        printf("Error in conversion.\n");
    }
}

// Function to validate if the input string is a valid decimal
int isValidDecimal(char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        if (!isdigit(input[i]) && input[i] != '-') {
            return 0; // Not a valid decimal
        }
    }
    return 1; // Valid decimal found
}

// Function to convert decimal to hexadecimal string
int decimalToHexString(int decimal, char *hexString, size_t size) {
    if (size < 10) return 0; // Not enough space

    // Convert decimal to hexadecimal
    snprintf(hexString, size, "0x%X", decimal);
    return 1; // Success
}