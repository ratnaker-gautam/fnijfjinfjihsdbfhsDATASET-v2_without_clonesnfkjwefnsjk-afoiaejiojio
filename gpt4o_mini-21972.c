//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to sanitize user input by removing any disallowed characters
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_LENGTH];
    int j = 0;

    // Allowed characters: a-z, A-Z, 0-9 and a few special characters
    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_LENGTH; i++) {
        if (isalnum(input[i]) || input[i] == '_' || input[i] == '-') {
            sanitized[j++] = input[i];
        } else {
            // Alert: Unallowed character detected!
            printf("Warning: Unallowed character '%c' detected and removed.\n", input[i]);
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string

    // Copy sanitized string back to input
    strcpy(input, sanitized);
}

// Function to check if input length is valid
int is_length_valid(const char *input) {
    return strlen(input) > 0 && strlen(input) < MAX_INPUT_LENGTH;
}

// Function to read user input
void read_input(char *input, size_t size) {
    if (fgets(input, size, stdin) != NULL) {
        // Remove trailing newline character
        input[strcspn(input, "\n")] = '\0';
    } else {
        // Handle error reading input
        printf("Error reading input. Please try again.\n");
        exit(EXIT_FAILURE);
    }
}

// Main function
int main() {
    char user_input[MAX_INPUT_LENGTH];

    printf("Welcome to the paranoid input sanitizer!\n");
    printf("Please enter a string (max %d characters). Only alphanumeric, '_', and '-' are allowed:\n", MAX_INPUT_LENGTH - 1);

    // Read user input
    read_input(user_input, sizeof(user_input));

    // Output initial input for user's awareness
    printf("You entered: '%s'\n", user_input);

    // Sanitize the input
    sanitize_input(user_input);

    // Verify the input length
    if (!is_length_valid(user_input)) {
        printf("Sanitized input is not valid. Exiting...\n");
        return EXIT_FAILURE;
    }

    // Display the sanitized input
    printf("Sanitized input: '%s'\n", user_input);

    // Simulate further processing with sanitized input
    printf("Processing sanitized input...\n");
    // Potentially dangerous operations would go here (hypothetically)
    
    // Sanity check before proceeding
    if (strcmp(user_input, "") == 0) {
        printf("Sanitized input cannot be empty. Exiting...\n");
        return EXIT_FAILURE;
    }

    printf("Sanitized input '%s' processed successfully.\n", user_input);
    printf("Thank you for using the paranoid input sanitizer!\n");

    return EXIT_SUCCESS;
}