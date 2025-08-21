//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to sanitize user input by removing unwanted characters
void sanitize_input(char *input) {
    char sanitized[MAX_LENGTH];
    int idx = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        // Allow alphanumeric characters and some special characters
        if (isalnum(input[i]) || input[i] == ' ' || input[i] == '_') {
            sanitized[idx++] = input[i];
        }
    }
    sanitized[idx] = '\0'; // Null-terminate the sanitized string

    // Copy the sanitized string back to the original input
    strcpy(input, sanitized);
}

// Recursive function to get user input and sanitize it
void get_sanitized_input(char *input, int max_length, int attempt) {
    if (attempt > 3) {
        printf("Too many attempts! Exiting.\n");
        exit(1);
    }

    printf("Enter your input (Attempt %d of 3): ", attempt);
    fgets(input, max_length, stdin);

    // Remove the newline character if it exists
    input[strcspn(input, "\n")] = 0;

    sanitize_input(input);

    // Check if the sanitized input is empty
    if (strlen(input) == 0) {
        printf("Input is empty after sanitization. Please try again.\n");
        get_sanitized_input(input, max_length, attempt + 1); // Recursive call
    } else {
        printf("Sanitized input: \"%s\"\n", input);
    }
}

// Function to start the input process
void prompt_user() {
    char user_input[MAX_LENGTH];

    // Start the recursive input process
    get_sanitized_input(user_input, MAX_LENGTH, 1);
}

// Main function
int main() {
    printf("Welcome to the Input Sanitizer Program!\n");
    prompt_user();
    printf("Thank you for using the Input Sanitizer. Goodbye!\n");
    return 0;
}