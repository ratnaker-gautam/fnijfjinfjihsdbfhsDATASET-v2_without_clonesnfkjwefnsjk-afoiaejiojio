//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to sanitize input by removing special characters and trimming spaces
void sanitizeInput(const char *input, char *output) {
    int j = 0; // Output index
    int inWord = 0; // Word flag to track if we are inside a word
    
    for (int i = 0; input[i] != '\0'; i++) {
        // Check for alphanumeric characters
        if (isalnum(input[i])) {
            output[j++] = input[i];
            inWord = 1; // We are inside a word
        } else if (isspace(input[i]) && inWord) {
            // Add a single space if we are transitioning from a word to whitespace
            output[j++] = ' ';
        }
    }

    // Null terminate the output string
    if (j > 0 && output[j - 1] == ' ') {
        j--; // Remove the trailing space if any
    }
    output[j] = '\0';
}

// Function to get user input
void getUserInput(char *input) {
    printf("Enter your input (max %d characters):\n", MAX_INPUT_LENGTH - 1);
    if (fgets(input, MAX_INPUT_LENGTH, stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
    }
}

int main() {
    char rawInput[MAX_INPUT_LENGTH];
    char sanitizedInput[MAX_INPUT_LENGTH];

    printf("Welcome to the Input Sanitizer!\n");
    printf("==================================\n");

    while (1) {
        // Get raw user input
        getUserInput(rawInput);

        // End the loop if user inputs "exit"
        if (strcmp(rawInput, "exit") == 0) {
            printf("Exiting the Input Sanitizer. Goodbye!\n");
            break;
        }

        // Sanitize the input
        sanitizeInput(rawInput, sanitizedInput);

        // Display the sanitized output
        printf("\nSanitized Input: '%s'\n", sanitizedInput);
        printf("==================================\n");
    }

    return 0;
}