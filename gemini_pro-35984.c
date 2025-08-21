//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Define the maximum length of user input
#define MAX_INPUT_LENGTH 1024

// Define the list of allowed characters
char allowed_chars[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.";

// Function to check if a string contains only allowed characters
bool is_valid_string(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (!strchr(allowed_chars, str[i])) {
            return false;
        }
    }
    return true;
}

// Function to sanitize user input
char *sanitize_input(char *input) {
    // Allocate memory for the sanitized input
    char *sanitized_input = malloc(strlen(input) + 1);
    if (sanitized_input == NULL) {
        return NULL;
    }

    // Copy the sanitized input into the allocated memory
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (strchr(allowed_chars, input[i])) {
            sanitized_input[j++] = input[i];
        }
    }
    sanitized_input[j] = '\0';

    // Return the sanitized input
    return sanitized_input;
}

// Main function
int main() {
    // Prompt the user for input
    printf("Please enter your input: ");

    // Get user input
    char input[MAX_INPUT_LENGTH];
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Sanitize the user input
    char *sanitized_input = sanitize_input(input);
    if (sanitized_input == NULL) {
        printf("Error: Could not allocate memory for sanitized input.\n");
        return 1;
    }

    // Check if the sanitized input is valid
    if (!is_valid_string(sanitized_input)) {
        printf("Error: Input contains invalid characters.\n");
        free(sanitized_input);
        return 1;
    }

    // Print the sanitized input
    printf("Sanitized input: %s\n", sanitized_input);

    // Free the allocated memory
    free(sanitized_input);

    return 0;
}