//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to sanitize user input
void sanitize_input(char *input, char *sanitized) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        // Allow letters, digits, and underscores only
        if (isalnum(input[i]) || input[i] == '_') {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
}

// Function to validate the username
int validate_username(const char *username) {
    size_t len = strlen(username);
    // Username should be between 3 and 15 characters
    if (len < 3 || len > 15) {
        return 0; // Invalid username length
    }
    return 1; // Valid username length
}

int main() {
    char input[MAX_LENGTH];
    char sanitized[MAX_LENGTH];

    printf("Welcome to the User Input Sanitizer!\n");
    printf("Please enter a username (only letters, numbers, and underscores allowed): ");
    
    // Read user input
    fgets(input, sizeof(input), stdin);

    // Remove newline character if present
    size_t input_length = strlen(input);
    if (input_length > 0 && input[input_length - 1] == '\n') {
        input[input_length - 1] = '\0';
    }

    // Sanitize the input
    sanitize_input(input, sanitized);
    
    // Output the sanitized username
    printf("Sanitized Username: \"%s\"\n", sanitized);

    // Validate the sanitized username
    if (validate_username(sanitized)) {
        printf("Username is valid!\n");
    } else {
        printf("Invalid username! It must be between 3 and 15 characters long.\n");
    }

    printf("Thank you for using the User Input Sanitizer. Goodbye!\n");
    return 0;
}