//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define UNSAFE_CHARS ";&|`\\\"\''<>"

void sanitize_input(char *input);
int is_safe_char(char c);

int main() {
    char user_input[MAX_INPUT_SIZE];

    printf("Welcome to the User Input Sanitizer!\n");
    printf("Please enter your input (max %d characters):\n", MAX_INPUT_SIZE - 1);
    
    // Use fgets to get user input
    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        // Remove newline character if it's there
        user_input[strcspn(user_input, "\n")] = 0;

        // Sanitize the input
        sanitize_input(user_input);

        printf("Sanitized input: %s\n", user_input);
        
        // Normal operation following user input sanitization
        // For demonstration, we'll simply echo the sanitized input
        printf("Now executing a further operation with your input: %s\n", user_input);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_SIZE];
    int j = 0;

    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_SIZE - 1; i++) {
        if (is_safe_char(input[i])) {
            sanitized[j++] = input[i];
        } else {
            // Optionally log or handle unsafe characters
            printf("Warning: Unsafe character '%c' removed from input.\n", input[i]);
        }
    }
    sanitized[j] = '\0';

    // Copy sanitized string back to the original input
    strncpy(input, sanitized, MAX_INPUT_SIZE - 1);
    input[MAX_INPUT_SIZE - 1] = '\0'; // Ensure null-termination
}

int is_safe_char(char c) {
    // Check if the character is safe
    return (isalnum(c) || isspace(c) || strchr("_.-+@", c));
}