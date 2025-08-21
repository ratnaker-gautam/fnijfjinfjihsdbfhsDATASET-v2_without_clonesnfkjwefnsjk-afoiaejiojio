//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// Function to sanitize the user input
void sanitizeInput(char *input) {
    char sanitized[256]; // Buffer for sanitized input
    int j = 0; // Index for sanitized input

    // Loop through each character in the input
    for (int i = 0; input[i] != '\0'; i++) {
        // Check if the character is alphanumeric or space
        if ((input[i] >= 'A' && input[i] <= 'Z') ||
            (input[i] >= 'a' && input[i] <= 'z') ||
            (input[i] >= '0' && input[i] <= '9') ||
            (input[i] == ' ')) {
            // Add it to the sanitized buffer
            sanitized[j] = input[i];
            j++;
        }
    }

    sanitized[j] = '\0'; // Null-terminate the sanitized string
    strcpy(input, sanitized); // Copy sanitized string back to input
}

// Function to prompt and get user input
void getUserInput() {
    char input[256];

    printf("Please enter a string (letters, numbers, and spaces only): ");
    
    // Use fgets to get user input safely (avoiding buffer overflow)
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character added by fgets
        input[strcspn(input, "\n")] = 0;

        // Sanitize the user input
        sanitizeInput(input);

        // Display sanitized input
        printf("Sanitized Input: '%s'\n", input);
    } else {
        printf("Error reading input.\n");
    }
}

// Function to demonstrate input processing multiple times
void repeatUserInput() {
    char choice;

    do {
        getUserInput();

        printf("Do you want to enter another string? (y/n): ");
        choice = getchar(); // Get user choice
        getchar(); // Consume the newline character left in the buffer

        // Check if the choice is not 'y'
        if (choice != 'y') {
            break; // Exit the loop if not 'y'
        }

    } while (true);

    printf("Thank you for using the input sanitizer. Goodbye!\n");
}

int main() {
    printf("=== User Input Sanitizer ===\n");
    repeatUserInput(); // Start the user input process
    return 0;
}