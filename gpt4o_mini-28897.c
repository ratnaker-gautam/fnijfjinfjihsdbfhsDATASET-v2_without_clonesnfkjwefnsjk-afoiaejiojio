//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

// Function to sanitize user input
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_SIZE];
    int j = 0;
    
    // Loop through each character in the input
    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_SIZE - 1; i++) {
        char current = input[i];

        // Allow alphanumeric characters and basic punctuation
        if (isalnum(current) || current == ' ' || current == '.' || current == ',' || current == '!' || current == '?') {
            sanitized[j++] = current;
        } else if (current == '\\') {
            // Escape sequences, allow for double slashes
            if (input[i + 1] == '\\' && j < MAX_INPUT_SIZE - 2) {
                sanitized[j++] = '\\';
                sanitized[j++] = '\\';
                i++; // Skip the next backward slash
            }
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
    strcpy(input, sanitized); // Copy sanitized input back to original
}

// Function to interact with the user
void interact_with_user() {
    char user_input[MAX_INPUT_SIZE];

    printf("Welcome to the Enchanted Input Sanitizer!\n");
    printf("Please enter a magical phrase (up to %d characters):\n", MAX_INPUT_SIZE - 1);
    
    while (1) {
        printf("> ");
        fgets(user_input, MAX_INPUT_SIZE, stdin);
        
        // Remove newline character if present
        user_input[strcspn(user_input, "\n")] = 0;

        // Sanitize the input
        sanitize_input(user_input);
        
        // If input is empty after sanitization, break the loop
        if (strcmp(user_input, "") == 0) {
            printf("You have cast the spell of silence! Exiting...\n");
            break;
        }

        // Display the sanitized input
        printf("Your sanitized phrase is: \"%s\"\n", user_input);
    }
}

int main() {
    interact_with_user();
    return 0;
}