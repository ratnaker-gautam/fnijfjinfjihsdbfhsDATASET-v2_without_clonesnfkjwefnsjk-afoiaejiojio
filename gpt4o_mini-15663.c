//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to sanitize user input
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_LENGTH];
    int j = 0;

    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_LENGTH; i++) {
        // Allow only letters, numbers, spaces, and some allowed symbols
        if (isalnum(input[i]) || isspace(input[i]) || input[i] == '.' || input[i] == ',' || input[i] == '-') {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
    strcpy(input, sanitized); // Copy sanitized input back to original
}

// Function to display a menu for the user
void display_menu() {
    printf("========================================\n");
    printf("           User Input Sanitizer        \n");
    printf("========================================\n");
    printf("1. Input String\n");
    printf("2. Exit\n");
    printf("========================================\n");
}

// Function to handle user input
void handle_user_input() {
    char input[MAX_INPUT_LENGTH];

    while (1) {
        display_menu();
        printf("Choose an option (1 or 2): ");
        fgets(input, MAX_INPUT_LENGTH, stdin); // Read user input
        input[strcspn(input, "\n")] = 0; // Remove trailing newline

        // Check option selected by user
        if (strcmp(input, "1") == 0) {
            printf("Enter a string to sanitize: ");
            fgets(input, MAX_INPUT_LENGTH, stdin);
            input[strcspn(input, "\n")] = 0; // Remove trailing newline
            sanitize_input(input); // Sanitize user input
            printf("Sanitized input: '%s'\n", input);
        } else if (strcmp(input, "2") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break; // Exit the loop and program
        } else {
            printf("Invalid option. Please try again.\n");
        }
    }
}

// Main function
int main() {
    printf("Welcome to the User Input Sanitizer Program!\n");
    handle_user_input(); // Start handling user input
    return 0;
}