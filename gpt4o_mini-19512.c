//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

// Function to sanitize input by removing unwanted characters
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_SIZE];
    int j = 0;

    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_SIZE - 1; i++) {
        // Sanitize based on allowed characters (alphanumeric and spaces)
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string

    // Copy back the sanitized string to input
    strcpy(input, sanitized);
}

// Function to display the result
void display_result(const char *original, const char *sanitized) {
    printf("\nOriginal Input: \"%s\"", original);
    printf("\nSanitized Input: \"%s\"\n", sanitized);
}

// Main function to handle user input
int main() {
    char user_input[MAX_INPUT_SIZE];
    char sanitized_input[MAX_INPUT_SIZE];

    printf("Welcome to the Input Sanitizer!\n");
    printf("Please enter a string (max: %d characters):\n", MAX_INPUT_SIZE - 1);
    
    // Get user input
    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        // Remove trailing newline character
        user_input[strcspn(user_input, "\n")] = 0;
        
        // Sanitize the input
        strcpy(sanitized_input, user_input);
        sanitize_input(sanitized_input);
        
        // Display results
        display_result(user_input, sanitized_input);
    } else {
        printf("Error reading input. Please try again.\n");
    }

    return 0;
}