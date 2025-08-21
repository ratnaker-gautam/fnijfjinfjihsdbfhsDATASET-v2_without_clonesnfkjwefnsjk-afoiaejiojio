//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to clean input strings
void sanitize_input(char *input) {
    char *p = input;
    // Remove trailing newline character if it exists
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
    
    // Create a new buffer to store sanitized input
    char sanitized[MAX_INPUT_LENGTH];
    int index = 0;

    for (int i = 0; i < strlen(input); i++) {
        // Allow only alphanumeric characters and spaces
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[index++] = input[i];
        }
    }
    sanitized[index] = '\0'; // Null terminate the sanitized string

    // Copy sanitized input back to the original input variable
    strncpy(input, sanitized, MAX_INPUT_LENGTH);
    input[MAX_INPUT_LENGTH - 1] = '\0'; // Ensure null termination
}

// Function to demonstrate a user input form
void user_input_form() {
    char user_input[MAX_INPUT_LENGTH];

    printf("Welcome to the User Input Sanitizer Program\n");
    printf("Please enter a string (max %d characters): \n", MAX_INPUT_LENGTH - 1);
    
    // Get user input
    if (fgets(user_input, MAX_INPUT_LENGTH, stdin) != NULL) {
        // Sanitize the user input
        sanitize_input(user_input);

        // Output the sanitized input
        printf("Sanitized input: \"%s\"\n", user_input);
    } else {
        printf("Error reading input.\n");
    }
}

// Main function: Entry point of the program
int main() {
    // Run the user input form multiple times for demonstration
    int continue_input = 1;
    while (continue_input) {
        user_input_form();
        
        char choice;
        printf("Would you like to enter another string? (y/n): ");
        choice = getchar();
        getchar(); // Consume the newline character left by getchar
        
        if (choice == 'n' || choice == 'N') {
            continue_input = 0;
        }
    }

    printf("Thank you for using the User Input Sanitizer Program. Goodbye!\n");
    return 0;
}