//GPT-4o-mini DATASET v1.0 Category: Hexadecimal Converter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 100

// Function prototypes
void convertToHex(int decimal, char *hex);
int isValidDecimal(const char *input);
void clearBuffer();

// Main function
int main() {
    char userInput[MAX_INPUT_SIZE];
    char hexOutput[MAX_INPUT_SIZE];
    
    printf("Welcome to the Decimal to Hexadecimal Converter!\n");
    printf("Please enter a decimal number to convert (or type 'exit' to quit): \n");

    while (1) {
        clearBuffer();
        printf("Input: ");
        fgets(userInput, MAX_INPUT_SIZE, stdin);

        // Removing newline character from fgets
        userInput[strcspn(userInput, "\n")] = '\0';

        // Checking for exit condition
        if (strcmp(userInput, "exit") == 0) {
            break;
        }

        // Validating user input
        if (!isValidDecimal(userInput)) {
            printf("Invalid input! Please enter a valid decimal number.\n");
            continue;
        }

        // Convert string input to integer
        int decimalNumber = atoi(userInput);

        // Calling the function to convert decimal to hexadecimal
        convertToHex(decimalNumber, hexOutput);
        
        // Display the result
        printf("Hexadecimal: %s\n", hexOutput);
    }

    printf("Thank you for using the converter. Goodbye!\n");
    return 0;
}

// Function to convert decimal to hexadecimal
void convertToHex(int decimal, char *hex) {
    sprintf(hex, "%X", decimal); // Using uppercase hex letters
}

// Function to validate if the input is a valid decimal number
int isValidDecimal(const char *input) {
    // Check for empty input
    if (*input == '\0') {
        return 0; // Invalid input
    }

    // Traverse each character in the input string
    for (size_t i = 0; i < strlen(input); ++i) {
        if (!isdigit(input[i])) { // Check if the character is not a digit
            return 0; // Invalid input
        }
    }

    return 1; // Input is valid
}

// Function to clear the input buffer (if needed)
void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // Clear until newline or EOF
}