//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100
#define ALLOWED_SPECIAL_CHARS "!@#$%^&*()_+-=[]{}|;:'\",.<>?/`~ " // Define allowed special characters

// Function to sanitize user input
void sanitize_input(const char *input, char *sanitized_output) {
    int j = 0; // Index for sanitized output
    for (int i = 0; i < strlen(input); i++) {
        char current_char = input[i];

        // Check if the character is alphanumeric or in the allowed special characters
        if (isalnum(current_char) || strchr(ALLOWED_SPECIAL_CHARS, current_char)) {
            sanitized_output[j++] = current_char; // Add to sanitized output
        }
    }
    sanitized_output[j] = '\0'; // Null-terminate the sanitized string
}

// Function to display the original and sanitized input
void display_inputs(const char *original, const char *sanitized) {
    printf("Original Input: \"%s\"\n", original);
    printf("Sanitized Input: \"%s\"\n", sanitized);
}

// Main function
int main() {
    char user_input[MAX_INPUT_LENGTH]; // Buffer to hold user input
    char sanitized_output[MAX_INPUT_LENGTH]; // Buffer for sanitized output

    printf("Enter a string (max length %d characters): ", MAX_INPUT_LENGTH - 1);
    
    // Get user input
    if (fgets(user_input, MAX_INPUT_LENGTH, stdin) != NULL) {
        // Remove trailing newline character if present
        user_input[strcspn(user_input, "\n")] = 0;

        // Sanitize the input
        sanitize_input(user_input, sanitized_output);
        
        // Display original and sanitized inputs
        display_inputs(user_input, sanitized_output);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    // Further enhance user interaction
    char another_input[MAX_INPUT_LENGTH];
    printf("\nWould you like to sanitize another input? (yes/no): ");
    
    if (fgets(another_input, sizeof(another_input), stdin) != NULL) {
        // Remove trailing newline
        another_input[strcspn(another_input, "\n")] = 0;
        
        if (strcasecmp(another_input, "yes") == 0) {
            main(); // Recursion for another input if desired
        } else if (strcasecmp(another_input, "no") == 0) {
            printf("Exiting the program. Goodbye!\n");
        } else {
            fprintf(stderr, "Invalid response. Exiting the program.\n");
        }
    } else {
        fprintf(stderr, "Failed to read input. Exiting.\n");
    }

    return EXIT_SUCCESS;
}