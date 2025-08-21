//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to sanitize user input
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_LENGTH] = {0};
    int j = 0;

    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_LENGTH - 1; i++) {
        // Allow only alphanumeric characters and spaces
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null terminate the sanitized string
    strcpy(input, sanitized); // Copy sanitized input back to original
}

// Function to check if the input is valid (can be extended as needed)
int is_valid_input(const char *input) {
    return strlen(input) > 0; // Basic check: input should not be empty
}

// Main program
int main() {
    char user_input[MAX_INPUT_LENGTH];

    printf("Welcome to the Brave Input Sanitizer!\n");
    printf("Please enter your input (max %d characters):\n", MAX_INPUT_LENGTH - 1);

    // Read user input
    if (!fgets(user_input, sizeof(user_input), stdin)) {
        fprintf(stderr, "Error reading input!\n");
        return 1;
    }

    // Remove the newline character if it's there
    size_t len = strlen(user_input);
    if (len > 0 && user_input[len - 1] == '\n') {
        user_input[len - 1] = '\0';
    }

    // Sanitize the user input
    sanitize_input(user_input);

    // Validate the sanitized input
    if (is_valid_input(user_input)) {
        printf("Sanitized Input: '%s'\n", user_input);
    } else {
        printf("Invalid Input: Input cannot be empty.\n");
    }

    // Add more functionality if needed
    // For example, allowing users to enter commands
    while (1) {
        printf("\nWould you like to enter another input? (yes/no): ");
        char response[4];
        if (!fgets(response, sizeof(response), stdin)) {
            fprintf(stderr, "Error reading response!\n");
            break;
        }
        // Sanitize the response
        sanitize_input(response);
        
        // Check for exit condition
        if (strcasecmp(response, "no") == 0) {
            printf("Thank you for using the Brave Input Sanitizer! Goodbye!\n");
            break;
        } else if (strcasecmp(response, "yes") != 0) {
            printf("Invalid response. Please enter 'yes' or 'no'.\n");
            continue;
        }

        printf("Please enter your next input:\n");
        if (!fgets(user_input, sizeof(user_input), stdin)) {
            fprintf(stderr, "Error reading input!\n");
            break;
        }
        
        // Remove the newline character
        len = strlen(user_input);
        if (len > 0 && user_input[len - 1] == '\n') {
            user_input[len - 1] = '\0';
        }

        // Sanitize and validate again
        sanitize_input(user_input);
        if (is_valid_input(user_input)) {
            printf("Sanitized Input: '%s'\n", user_input);
        } else {
            printf("Invalid Input: Input cannot be empty.\n");
        }
    }

    return 0;
}