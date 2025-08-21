//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT 256
#define ALLOWED_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"

// Function to check if the entered input is valid
int isValidInput(const char *input) {
    // Check each character in the input
    while (*input) {
        if (!strchr(ALLOWED_CHARS, *input)) {
            return 0; // Invalid character found
        }
        input++;
    }
    return 1; // All characters are valid
}

// Function to sanitize user input
void sanitizeInput(const char *input, char *output) {
    // Initialize output
    output[0] = '\0';
    
    // Sanitize input
    while (*input) {
        if (strchr(ALLOWED_CHARS, *input)) {
            strncat(output, (char[]){*input, '\0'}, 1); // Add valid char to output
        }
        input++;
    }
}

// Main function
int main() {
    char userInput[MAX_INPUT];
    char sanitizedInput[MAX_INPUT];

    printf("Welcome to the C User Input Sanitizer!\n");
    printf("Please enter your input (only letters, numbers, and underscores are allowed):\n");

    // Get user input
    if (fgets(userInput, sizeof(userInput), stdin) != NULL) {
        // Remove trailing newline character if present
        userInput[strcspn(userInput, "\n")] = 0;

        // Validate the input
        if (!isValidInput(userInput)) {
            printf("Invalid input detected! Only letters, numbers, and underscores are allowed.\n");
            return EXIT_FAILURE;
        }

        // Sanitize the input
        sanitizeInput(userInput, sanitizedInput);
    
        printf("Sanitized input: %s\n", sanitizedInput);
    } else {
        printf("Error reading input. Please try again.\n");
        return EXIT_FAILURE;
    }

    // An encouraging message
    printf("Congratulations! You've successfully sanitized your input!\n");
    printf("Always remember, clean inputs lead to clean outputs.\n");

    return EXIT_SUCCESS;
}