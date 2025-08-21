//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Maximum size of the input 
#define MAX_INPUT_SIZE 256

// Function prototypes
void sanitizeInput(char *input);
int isValidCharacter(char ch);
void strToLower(char *str);
void displayOutput(const char *input);

int main() {
    char input[MAX_INPUT_SIZE];

    printf("Enter a string (max %d characters): ", MAX_INPUT_SIZE - 1);
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character from the input
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        sanitizeInput(input);
        displayOutput(input);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

// Function to sanitize the input
void sanitizeInput(char *input) {
    char sanitized[MAX_INPUT_SIZE];
    int j = 0;

    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_SIZE - 1; i++) {
        if (isValidCharacter(input[i])) {
            sanitized[j++] = input[i];
        } else {
            // Optionally replace invalid characters with an underscore
            sanitized[j++] = '_';
        }
    }
    sanitized[j] = '\0';

    // Convert sanitized input to lowercase
    strToLower(sanitized);

    // Copy sanitized string back to input
    strcpy(input, sanitized);
}

// Function to check if a character is valid
int isValidCharacter(char ch) {
    // Allow alphanumeric characters and a few special characters
    return isalnum(ch) || ch == ' ' || ch == '-' || ch == '_' || ch == '.';
}

// Function to convert a string to lowercase
void strToLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to display the output
void displayOutput(const char *input) {
    printf("Sanitized Input: %s\n", input);
}