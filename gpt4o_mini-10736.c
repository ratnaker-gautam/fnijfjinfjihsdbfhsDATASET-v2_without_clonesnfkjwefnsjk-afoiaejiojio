//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 20

// Function to check if a string is a valid decimal number
int isValidDecimal(const char* str) {
    // Check for empty string
    if (str == NULL || strlen(str) == 0) {
        printf("Error: Input is empty.\n");
        return 0;
    }

    // Allow optional leading '+' or '-' sign
    int startIndex = (str[0] == '-' || str[0] == '+') ? 1 : 0;

    // Validate each character
    for (int i = startIndex; i < strlen(str); i++) {
        if (!isdigit(str[i])) {
            printf("Error: Invalid character '%c' in input. Only digits are allowed.\n", str[i]);
            return 0;
        }
    }
    return 1;
}

// Function to convert a decimal number to hexadecimal
void decimalToHex(const char* decimalStr) {
    // Convert string to long long to ensure handling of large values
    long long decimalValue = atoll(decimalStr);
    char hexStr[MAX_LENGTH];

    // Convert to hexadecimal
    snprintf(hexStr, sizeof(hexStr), "%llx", decimalValue); // Format as hex

    // Show the results with paranoia about the representation
    printf("Decimal: %lld\n", decimalValue);
    printf("Hexadecimal: %s\n", hexStr);
}

// Main function
int main() {
    // Initialize input buffer
    char input[MAX_LENGTH];

    // Infinite loop to keep asking for valid input
    while (1) {
        printf("Enter a decimal integer to convert to hexadecimal (or 'exit' to quit): ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Error: Failed to read input.\n");
            continue; // Ask for input again if read fails
        }

        // Strip newline character
        input[strcspn(input, "\n")] = 0;

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the program. Stay safe!\n");
            break; // Exit the loop if the user wants to quit
        }

        // Validate the input
        if (isValidDecimal(input)) {
            // Proceed with conversion if valid
            decimalToHex(input);
        } else {
            printf("Warning: Input was invalid. Please try again.\n");
        }
    }

    return 0; // Signal successful completion
}