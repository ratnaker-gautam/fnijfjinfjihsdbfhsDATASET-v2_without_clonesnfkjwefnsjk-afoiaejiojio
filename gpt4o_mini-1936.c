//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

// Function to sanitize user input by removing unwanted characters
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_SIZE];
    int j = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0';  // Null terminate the sanitized string

    // Copy sanitized data back to the original input
    strcpy(input, sanitized);
}

// Function to check if the input string is safe for usage (no special characters)
int is_safe_input(const char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        if (!isalnum(input[i]) && !isspace(input[i])) {
            return 0; // Not safe
        }
    }
    return 1; // Safe
}

// Function to read user input
void read_input(char *input) {
    printf("Enter your input (max %d characters): ", MAX_INPUT_SIZE - 1);
    if (fgets(input, MAX_INPUT_SIZE, stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
    }
}

// Function to display the processed input
void display_output(const char *input) {
    printf("Sanitized input: %s\n", input);
}

// Main function where the program execution starts
int main() {
    char user_input[MAX_INPUT_SIZE];

    // Loop to continuously read and sanitize input
    while (1) {
        read_input(user_input);

        // Check the length of input
        if (strlen(user_input) == 0) {
            printf("No input provided. Exiting...\n");
            break;
        }

        // Sanitize the input
        sanitize_input(user_input);

        // Validate if the sanitized input is safe
        if (!is_safe_input(user_input)) {
            printf("Input contains unsafe characters after sanitization!\n");
            continue; // Restart the loop to ask for new input
        }

        // Display the sanitized input
        display_output(user_input);

        // Ask if the user wants to continue
        char choice;
        printf("Do you want to input again? (y/n): ");
        choice = getchar();
        getchar(); // Consume the newline character left in the buffer

        if (choice != 'y' && choice != 'Y') {
            printf("Exiting the program. Goodbye!\n");
            break;
        }
    }

    return 0;
}