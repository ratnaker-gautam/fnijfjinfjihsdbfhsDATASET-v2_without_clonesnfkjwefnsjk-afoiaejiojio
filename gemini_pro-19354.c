//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum input size
#define MAX_INPUT_SIZE 1024

// Define the allowed characters for user input
char allowed_chars[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 ";

// Function to sanitize user input
char *sanitize_input(char *input) {
    // Allocate memory for the sanitized input
    char *sanitized_input = malloc(MAX_INPUT_SIZE);
    if (sanitized_input == NULL) {
        return NULL;
    }

    // Copy the user input to the sanitized input buffer
    strcpy(sanitized_input, input);

    // Iterate through the sanitized input buffer
    for (int i = 0; i < strlen(sanitized_input); i++) {
        // Check if the current character is allowed
        if (strchr(allowed_chars, sanitized_input[i]) == NULL) {
            // If the current character is not allowed, replace it with a space
            sanitized_input[i] = ' ';
        }
    }

    // Return the sanitized input
    return sanitized_input;
}

// Main function
int main() {
    // Get the user input
    char input[MAX_INPUT_SIZE];
    printf("Enter your input: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Sanitize the user input
    char *sanitized_input = sanitize_input(input);

    // Print the sanitized input
    printf("Sanitized input: %s", sanitized_input);

    // Free the memory allocated for the sanitized input
    free(sanitized_input);

    // Return 0
    return 0;
}