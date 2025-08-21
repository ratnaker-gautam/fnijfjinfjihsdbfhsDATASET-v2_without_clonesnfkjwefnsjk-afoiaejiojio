//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 256

// Function to sanitize input by removing unwanted characters
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_LENGTH];
    int j = 0;

    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_LENGTH; i++) {
        // Check for alphanumeric characters or common punctuation
        if (isalnum(input[i]) || isspace(input[i]) || input[i] == '.' || input[i] == ',') {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0';
    strncpy(input, sanitized, MAX_INPUT_LENGTH);
}

// Function to check if the string contains only valid characters
bool is_valid_input(const char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        if (!isalnum(input[i]) && !isspace(input[i]) && input[i] != '.' && input[i] != ',') {
            return false; // Contains invalid characters
        }
    }
    return true; // Only valid characters
}

// Function to request user input
void request_user_input(char *input) {
    printf("Enter a string (max %d characters): ", MAX_INPUT_LENGTH - 1);
    if (fgets(input, MAX_INPUT_LENGTH, stdin) != NULL) {
        // Remove the newline character that fgets captures
        input[strcspn(input, "\n")] = 0;
    } else {
        fprintf(stderr, "Error reading input.\n");
        exit(EXIT_FAILURE);
    }
}

int main() {
    char user_input[MAX_INPUT_LENGTH];

    // Request user input
    request_user_input(user_input);
    
    // Check if the input is valid
    if (!is_valid_input(user_input)) {
        fprintf(stderr, "Input contains invalid characters. Please use only alphanumeric characters, spaces, and '.', ','.\n");
        return EXIT_FAILURE;
    }

    // Sanitize the input
    sanitize_input(user_input);
    
    // Display the sanitized output
    printf("Sanitized input: %s\n", user_input);

    return EXIT_SUCCESS;
}