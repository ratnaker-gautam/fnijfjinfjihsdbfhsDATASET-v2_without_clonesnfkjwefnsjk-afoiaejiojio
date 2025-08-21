//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_SIZE];
    int index = 0;

    // Replace special characters
    for (int i = 0; input[i] != '\0' && index < MAX_INPUT_SIZE - 1; i++) {
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[index++] = input[i];
        } else {
            sanitized[index++] = '_'; // Replace with underscore for safety
        }
    }
    sanitized[index] = '\0'; // Null-terminate the sanitized string

    // Copy sanitized content back
    strncpy(input, sanitized, MAX_INPUT_SIZE);
}

void display_error() {
    printf("Warning: Invalid input detected!\n");
}

int main() {
    char user_input[MAX_INPUT_SIZE];

    printf("Welcome to the User Input Sanitizer!\n");
    printf("Please enter your input (Max %d characters): ", MAX_INPUT_SIZE - 1);

    // Taking user input
    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(user_input);
        if (len > 0 && user_input[len - 1] == '\n') {
            user_input[len - 1] = '\0';
        }

        // Sanitize input
        char original_input[MAX_INPUT_SIZE];
        strncpy(original_input, user_input, MAX_INPUT_SIZE);
        sanitize_input(user_input);

        // Display results
        printf("\nOriginal Input: '%s'\n", original_input);
        if (strcmp(original_input, user_input) != 0) {
            display_error();
        }
        printf("Sanitized Input: '%s'\n", user_input);

        // Additional operations can be placed here to utilize the sanitized input
        // For stability and reliability
    
        // Further processing of the sanitized data
        printf("Processing the sanitized input...\n");
        // Note: You can add your custom logic here.

    } else {
        printf("Input error occurred. Please try again.\n");
    }
    
    printf("Thank you for using the User Input Sanitizer! Have a great day!\n");
    return 0;
}