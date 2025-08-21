//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function declarations
void sanitizeInput(const char *input, char *output);
int isSecureCharacter(char c);
void handleError(const char *errorMessage);

// Main function
int main() {
    char userInput[MAX_INPUT_LENGTH];
    char sanitizedOutput[MAX_INPUT_LENGTH];

    printf("Welcome to the Input Sanitizer!\n");
    printf("Please enter your text: ");

    // Read input from the user
    if (fgets(userInput, sizeof(userInput), stdin) != NULL) {
        // Remove trailing newline character from input
        userInput[strcspn(userInput, "\n")] = 0;

        // Sanitize the input
        sanitizeInput(userInput, sanitizedOutput);

        // Display the sanitized output
        printf("Sanitized Output: %s\n", sanitizedOutput);
    } else {
        handleError("Error reading input.");
    }

    return 0;
}

// Function to sanitize input by allowing only secure characters
void sanitizeInput(const char *input, char *output) {
    size_t inputLength = strlen(input);
    size_t outputIndex = 0;

    for (size_t i = 0; i < inputLength; i++) {
        char currentChar = input[i];
        if (isSecureCharacter(currentChar)) {
            // Secure character found
            output[outputIndex++] = currentChar;
        }
    }
    output[outputIndex] = '\0'; // Null-terminate the output string
}

// Function to determine if a character is secure
int isSecureCharacter(char c) {
    // Allow letters, digits, spaces, and a few special characters
    return isalnum(c) || c == ' ' || c == '_' || c == '-';
}

// Function to handle errors gracefully
void handleError(const char *errorMessage) {
    fprintf(stderr, "Error: %s\n", errorMessage);
    exit(EXIT_FAILURE);
}