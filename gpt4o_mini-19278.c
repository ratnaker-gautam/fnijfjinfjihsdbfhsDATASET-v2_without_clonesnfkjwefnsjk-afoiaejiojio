//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function prototypes
void sanitizeInput(char *input);
int isValidCharacter(char c);
void getInput(char *buffer, size_t length);

// Main function
int main() {
    char userInput[MAX_INPUT_LENGTH];

    printf("Welcome to the User Input Sanitizer Program!\n");
    printf("Please enter a text (max %d characters):\n", MAX_INPUT_LENGTH - 1);
    
    // Get user input
    getInput(userInput, sizeof(userInput));

    // Perform input sanitization
    sanitizeInput(userInput);

    // Display sanitized input
    printf("Sanitized input: %s\n", userInput);

    return 0;
}

// Function to get input from the user safely
void getInput(char *buffer, size_t length) {
    if (fgets(buffer, length, stdin) != NULL) {
        size_t newLineIndex = strcspn(buffer, "\n");
        buffer[newLineIndex] = '\0'; // Remove the newline character
    } else {
        // Handle input error
        fprintf(stderr, "Error reading input.\n");
        buffer[0] = '\0'; // Ensure buffer is empty on error
    }
}

// Function to sanitize user input by removing invalid characters
void sanitizeInput(char *input) {
    char sanitizedInput[MAX_INPUT_LENGTH];
    int j = 0;

    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_LENGTH - 1; i++) {
        if (isValidCharacter(input[i])) {
            sanitizedInput[j++] = input[i]; // Copy valid character
        }
    }
    sanitizedInput[j] = '\0'; // Null-terminate sanitized string
    strcpy(input, sanitizedInput); // Copy sanitized result back to input
}

// Function to check if a character is valid
int isValidCharacter(char c) {
    // Allow alphanumeric characters and basic punctuation
    return (isalnum(c) || c == ' ' || c == '.' || c == ',' || 
            c == '?' || c == '!' || c == '\'' || c == '"');
}

// End of program