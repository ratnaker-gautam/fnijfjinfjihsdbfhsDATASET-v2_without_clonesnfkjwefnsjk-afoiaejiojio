//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

// Function to sanitize user input by removing unwanted characters
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_SIZE];
    int j = 0;

    // Iterate through each character in the input
    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_SIZE - 1; i++) {
        // Only allow alphanumeric characters and space
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null terminate the sanitized string

    // Copy sanitized data back to input
    strcpy(input, sanitized);
}

// Function to get user input and sanitize it
void get_user_input(char *input, const char *prompt) {
    printf("%s", prompt);
    if (fgets(input, MAX_INPUT_SIZE, stdin) != NULL) {
        // Remove trailing newline character if it's there
        input[strcspn(input, "\n")] = '\0';
        sanitize_input(input);
    } else {
        fprintf(stderr, "Error reading input.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to display the sanitized input
void display_sanitized_input(const char *input) {
    printf("Sanitized Input: \"%s\"\n", input);
}

// Function to demonstrate the complete input sanitizer flow
void run_input_sanitizer() {
    char input[MAX_INPUT_SIZE];

    // Get user input
    get_user_input(input, "Please enter your input: ");

    // Display sanitized input
    display_sanitized_input(input);
}

int main() {
    printf("Welcome to the User Input Sanitizer Program!\n");
    run_input_sanitizer();

    return 0;
}