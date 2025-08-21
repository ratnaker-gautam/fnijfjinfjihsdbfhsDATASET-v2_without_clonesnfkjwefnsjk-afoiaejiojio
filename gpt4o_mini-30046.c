//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function declarations
void sanitize_input(char *input);
int is_valid_character(char c);
void print_sanitized_input(const char *input);

int main() {
    char user_input[MAX_INPUT_LENGTH];

    printf("Welcome to the User Input Sanitizer!\n");
    printf("Please enter a string (max %d characters): ", MAX_INPUT_LENGTH - 1);

    // Get user input
    if (fgets(user_input, sizeof(user_input), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    // Remove newline character
    user_input[strcspn(user_input, "\n")] = 0;

    // Sanitize the input to remove unsafe characters
    sanitize_input(user_input);

    // Print the sanitized input
    print_sanitized_input(user_input);

    return EXIT_SUCCESS;
}

// Function to sanitize the input, removing undesired characters
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_LENGTH] = {0};
    int j = 0;

    for (int i = 0; i < strlen(input); i++) {
        char c = input[i];
        if (is_valid_character(c)) {
            sanitized[j++] = c;
        }
    }
    sanitized[j] = '\0';

    // Copy the sanitized string back to the input
    strncpy(input, sanitized, MAX_INPUT_LENGTH);
}

// Function to check if a character is valid
int is_valid_character(char c) {
    // Allow alphanumeric characters, spaces, and basic punctuation
    return (isalnum(c) || isspace(c) || c == '.' || c == ',' || c == '!' || c == '?');
}

// Function to print the sanitized input
void print_sanitized_input(const char *input) {
    printf("Sanitized Input: \"%s\"\n", input);
}