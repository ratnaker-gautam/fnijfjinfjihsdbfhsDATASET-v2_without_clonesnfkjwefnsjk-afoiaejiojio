//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to sanitize user input
void sanitize_input(const char *input, char *sanitized_output) {
    size_t j = 0; // Counter for sanitized output
    
    printf("Sanitizing input... Please wait! 🌟\n");
    
    for (size_t i = 0; i < strlen(input); i++) {
        // Check for alphanumeric characters and safe punctuations
        if (isalnum(input[i]) || input[i] == ' ' || input[i] == '.' || input[i] == ',' || input[i] == '-' || input[i] == '_') {
            sanitized_output[j++] = input[i]; // Add valid character to sanitized output
        } else {
            printf("⚠️ Ooops! Found a dangerous character: '%c'\n", input[i]);
        }
    }
    sanitized_output[j] = '\0'; // Null-terminate the sanitized string
    
    printf("🚀 Sanitization complete! Here is your clean input:\n");
}

int main() {
    char user_input[MAX_INPUT_LENGTH];
    char sanitized_input[MAX_INPUT_LENGTH];

    printf("🎉 Welcome to the Ultimate Input Sanitizer! 🎉\n");
    printf("Please enter your input: ");
    
    // Using fgets to securely read input from the user
    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        // Remove trailing newline character if it exists
        user_input[strcspn(user_input, "\n")] = '\0';
        
        // Call the sanitize function
        sanitize_input(user_input, sanitized_input);
        
        // Print the sanitized output
        printf("🧼 Final sanitized input: '%s'\n", sanitized_input);
    } else {
        printf("⛔️ Oh no! An error occurred while reading input. Please try again.\n");
    }

    printf("😊 Thank you for using the Ultimate Input Sanitizer. Stay safe!\n");
    return 0;
}