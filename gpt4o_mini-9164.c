//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

// Function to sanitize user input
void sanitizeInput(char *input, char *sanitizedOutput) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        // Remove leading/trailing whitespace
        if (isspace(input[i]) && j == 0) {
            continue; // skip leading spaces
        }
        if (isspace(input[i]) && input[i + 1] == '\0') {
            break; // stop on trailing spaces
        }
        
        // Allow only alphanumeric characters and basic punctuation
        if (isalnum(input[i]) || strchr(".,!?", input[i])) {
            sanitizedOutput[j++] = input[i];
        }
    }
    sanitizedOutput[j] = '\0'; // Null-terminate the sanitized output
}

// Function to display the sanitized input
void displaySanitizedInput(const char *input) {
    printf("Sanitized Input: \"%s\"\n", input);
}

// Function to read user input safely
void readUserInput(char *inputBuffer) {
    if (fgets(inputBuffer, MAX_INPUT_SIZE, stdin) == NULL) {
        perror("Error reading input");
        exit(EXIT_FAILURE);
    }
    inputBuffer[strcspn(inputBuffer, "\n")] = 0; // Remove newline character
}

int main() {
    char input[MAX_INPUT_SIZE];
    char sanitizedOutput[MAX_INPUT_SIZE];

    printf("Welcome to the visionary Input Sanitizer!\n");
    printf("Please enter your input, and let's make it safe:\n");

    // Read user input
    readUserInput(input);

    // Sanitize the input
    sanitizeInput(input, sanitizedOutput);

    // Display sanitized output
    displaySanitizedInput(sanitizedOutput);

    // Process the sanitized input (example: mock processing)
    printf("Processing the sanitized input...\n");
    // Here we might simulate some action based on the sanitized input.
    // For illustration, let's just print a success message.
    printf("Input processed successfully! Have a great day!\n");

    return 0;
}