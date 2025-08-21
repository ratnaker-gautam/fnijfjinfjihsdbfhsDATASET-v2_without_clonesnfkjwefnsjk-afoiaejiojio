//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

// Function prototypes
void getUserInput(char *buffer, size_t size);
void sanitizeInput(const char *input, char *output);
void printSanitizedInput(const char *sanitizedInput);

int main() {
    char input[MAX_INPUT_SIZE];
    char sanitizedInput[MAX_INPUT_SIZE];

    // Get user input
    getUserInput(input, sizeof(input));

    // Sanitize user input
    sanitizeInput(input, sanitizedInput);

    // Print sanitized input
    printSanitizedInput(sanitizedInput);

    return 0;
}

// Function to get user input
void getUserInput(char *buffer, size_t size) {
    printf("Please enter your input: ");
    if (fgets(buffer, size, stdin) == NULL) {
        perror("Error reading input");
        exit(EXIT_FAILURE);
    }

    // Remove the trailing newline character if it exists
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
}

// Function to sanitize input by removing unwanted characters
void sanitizeInput(const char *input, char *output) {
    size_t j = 0;
    for (size_t i = 0; input[i] != '\0'; i++) {
        char currentChar = input[i];
        // Allow only alphanumeric characters and spaces
        if (isalnum(currentChar) || isspace(currentChar)) {
            output[j++] = currentChar;
        }
    }
    output[j] = '\0'; // Null-terminate the sanitized string
}

// Function to print sanitized input
void printSanitizedInput(const char *sanitizedInput) {
    printf("Sanitized input: %s\n", sanitizedInput);
}