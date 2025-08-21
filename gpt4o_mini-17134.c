//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function declarations
void toHexadecimal(int decimalValue);
int validateInput(const char* input);
void clearInputBuffer();

int main() {
    char input[100];
    int decimalValue;
    int validInput = 0;

    printf("Welcome to the Paranoid Hexadecimal Converter!\n");
    printf("I need to be very careful with input, so please follow instructions.\n");

    while (!validInput) {
        printf("Enter a non-negative integer (I will check it thoroughly): ");
        fgets(input, sizeof(input), stdin);

        // Removing newline character if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        validInput = validateInput(input);
        if (validInput) {
            decimalValue = atoi(input);
            printf("Input is valid! Proceeding with conversion...\n");
            toHexadecimal(decimalValue);
        } else {
            printf("Input seems suspicious! Please try again with a valid non-negative integer.\n");
            clearInputBuffer();
        }
    }

    printf("Conversion complete! Remember, always verify your inputs!\n");
    return 0;
}

// Function to convert decimal to hexadecimal
void toHexadecimal(int decimalValue) {
    char hexValue[100];
    int index = 0;

    // Edge case for zero
    if (decimalValue == 0) {
        strcpy(hexValue, "0");
    } else {
        while (decimalValue != 0) {
            int remainder = decimalValue % 16;
            if (remainder < 10) {
                hexValue[index++] = (char)(remainder + '0');
            } else {
                hexValue[index++] = (char)(remainder - 10 + 'A');
            }
            decimalValue /= 16;
        }
        hexValue[index] = '\0';

        // Reversing the string to get correct hex value
        // As I don't trust the string library, I will do it manually.
        for (int i = 0; i < index / 2; i++) {
            char temp = hexValue[i];
            hexValue[i] = hexValue[index - i - 1];
            hexValue[index - i - 1] = temp;
        }
    }

    printf("Hexadecimal value: %s\n", hexValue);
}

// Function to validate the input
int validateInput(const char* input) {
    // Check if input is empty
    if (input == NULL || *input == '\0') {
        return 0; // Invalid
    }

    // Check each character in input string
    for (size_t i = 0; i < strlen(input); i++) {
        if (!isdigit(input[i])) {
            return 0; // Invalid
        }
    }

    // Add additional paranoia: Check for overflow when converting to int
    long num = strtol(input, NULL, 10);
    if (num < 0 || num > 2147483647) { // Assuming 32-bit integer limit
        return 0; // Invalid
    }

    return 1; // Valid input
}

// Function to clear the input buffer in case of invalid input
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    printf("I have cleared the input buffer! Ready for your next attempt.\n");
}