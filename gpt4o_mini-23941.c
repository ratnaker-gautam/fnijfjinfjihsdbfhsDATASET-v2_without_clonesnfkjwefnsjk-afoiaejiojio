//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to check if a string is safe for use
int is_safe_input(const char *input) {
    // Define disallowed characters
    const char *disallowed_chars = "<>\"'&%;(){}[]";
    
    // Check each character in the input
    for (size_t i = 0; i < strlen(input); i++) {
        if (strchr(disallowed_chars, input[i]) != NULL) {
            return 0; // Unsafe input found
        }
    }
    return 1; // Safe input
}

// Function to sanitize user input
void sanitize_input(char *input) {
    // Create a sanitized version
    char *sanitized = malloc(strlen(input) + 1);
    
    if (sanitized == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(1);
    }

    size_t j = 0;
    // Copy input to sanitized, avoiding disallowed characters
    for (size_t i = 0; i < strlen(input); i++) {
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string

    // Copy back sanitized data
    strcpy(input, sanitized);
    free(sanitized); // Free allocated memory
}

// Main function to demonstrate the sanitizer
int main() {
    char user_input[256];

    printf("Welcome to the Peaceful Input Sanitizer.\n");
    printf("Please enter a safe string (only alphanumeric and spaces allowed):\n");

    // Get user input
    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        // Remove newline character if present
        user_input[strcspn(user_input, "\n")] = 0;

        // Check if input is safe
        if (is_safe_input(user_input)) {
            printf("Your input is safe: %s\n", user_input);
        } else {
            printf("Your input contains unsafe characters. Sanitizing...\n");
            // Sanitize the input
            sanitize_input(user_input);
            printf("Sanitized input: %s\n", user_input);
        }
    } else {
        fprintf(stderr, "Error: Unable to read input.\n");
        return 1;
    }

    printf("Thank you for participating in our serene input gathering. Have a wonderful day!\n");

    return 0;
}