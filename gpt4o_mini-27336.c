//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define SANITIZED_INPUT_LENGTH 256

// Function to check for disallowed characters
int is_valid_char(char c) {
    // Allow alphanumeric characters and a few special characters
    return (isalnum(c) || c == '_' || c == '-' || c == '.' || c == ' ');
}

// Function to sanitize user input
void sanitize_input(const char *input, char *sanitized) {
    int j = 0; // Index for sanitized string
    for (int i = 0; input[i] != '\0' && j < SANITIZED_INPUT_LENGTH - 1; i++) {
        if (is_valid_char(input[i])) {
            sanitized[j++] = input[i]; // Valid character, add to sanitized
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
}

// Main Function
int main() {
    char user_input[MAX_INPUT_LENGTH];
    char sanitized_input[SANITIZED_INPUT_LENGTH];

    // Prompt the user for input
    printf("Enter your input (up to %d characters): ", MAX_INPUT_LENGTH - 1);
    if (fgets(user_input, MAX_INPUT_LENGTH, stdin) == NULL) {
        perror("Failed to read input");
        return EXIT_FAILURE;
    }

    // Remove newline character if present
    size_t len = strlen(user_input);
    if (len > 0 && user_input[len - 1] == '\n') {
        user_input[len - 1] = '\0';
    }

    // Sanitize the input
    sanitize_input(user_input, sanitized_input);

    // Display the sanitized input
    printf("Sanitized input: \"%s\"\n", sanitized_input);

    // Additional processing could go here...

    return EXIT_SUCCESS;
}