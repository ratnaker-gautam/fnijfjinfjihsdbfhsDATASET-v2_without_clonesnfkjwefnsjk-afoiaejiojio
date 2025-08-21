//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to sanitize input by removing unwanted characters
void sanitize_input(char *input) {
    char *ptr = input;
    while (*ptr) {
        // Allow only alphanumeric characters and spaces
        if (!isalnum((unsigned char)*ptr) && !isspace((unsigned char)*ptr)) {
            *ptr = ' '; // Replace with space
        }
        ptr++;
    }
}

// Function to read user input safely
void read_input(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin) != NULL) {
        // Remove trailing newline character
        buffer[strcspn(buffer, "\n")] = 0;
    }
}

// Function to display welcome message
void display_welcome() {
    printf("Welcome to the User Input Sanitizer!\n");
    printf("Please enter a string (alphanumeric characters and spaces are allowed):\n");
}

// Function to display results
void display_results(const char *original, const char *sanitized) {
    printf("\nOriginal Input: \"%s\"\n", original);
    printf("Sanitized Input: \"%s\"\n", sanitized);
}

int main() {
    char original_input[MAX_INPUT_LENGTH];
    char sanitized_input[MAX_INPUT_LENGTH];

    display_welcome();
    
    // Reading user input
    read_input(original_input, sizeof(original_input));

    // Copy original input to sanitized input
    strncpy(sanitized_input, original_input, sizeof(sanitized_input));
    sanitized_input[sizeof(sanitized_input) - 1] = '\0'; // Ensure null-termination

    // Sanitize the input
    sanitize_input(sanitized_input);

    // Display the results
    display_results(original_input, sanitized_input);

    return 0;
}