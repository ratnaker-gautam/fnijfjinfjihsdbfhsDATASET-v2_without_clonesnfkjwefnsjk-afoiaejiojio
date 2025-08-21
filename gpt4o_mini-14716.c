//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 256
#define MAX_SANITIZED_SIZE 255

// Function to sanitize user input by removing potentially harmful characters
void sanitize_input(const char *input, char *sanitized_output) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && j < MAX_SANITIZED_SIZE; i++) {
        // Allow only alpha-numeric characters and a handful of safe symbols
        if (isalnum(input[i]) || input[i] == '_' || input[i] == '-' || input[i] == ' ') {
            sanitized_output[j++] = input[i];
        } else {
            // Log the removal of potentially harmful input
            printf("Removed potential harmful character: '%c' from input\n", input[i]);
        }
    }
    sanitized_output[j] = '\0'; // Null-terminate the sanitized string
}

// Function to get and sanitize user input
void get_user_input(char *buffer) {
    char raw_input[BUFFER_SIZE];

    // Prompt user for input
    printf("Please enter your input (max %d characters): ", BUFFER_SIZE - 1);
    if (fgets(raw_input, sizeof(raw_input), stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        exit(EXIT_FAILURE);
    }

    // Remove the newline character if present
    raw_input[strcspn(raw_input, "\n")] = '\0';

    // Call the sanitization function
    sanitize_input(raw_input, buffer);
}

// Function to demonstrate processing with sanitized input
void process_input(const char *sanitized_input) {
    // Example processing for demonstration
    printf("Processed sanitized input: '%s'\n", sanitized_input);
}

int main() {
    char sanitized_input[MAX_SANITIZED_SIZE + 1];

    printf("=== User Input Sanitizer ===\n");

    // Loop to continuously accept user input
    while (1) {
        get_user_input(sanitized_input);

        // Check if the user entered "exit" command to break the loop
        if (strcmp(sanitized_input, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        // Proceed to process the sanitized input
        process_input(sanitized_input);
    }

    return 0;
}