//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to sanitize user input
void sanitize_input(char* input) {
    char sanitized[MAX_INPUT_LENGTH];
    int sanitized_index = 0;

    for (int i = 0; input[i] != '\0' && sanitized_index < MAX_INPUT_LENGTH - 1; i++) {
        // Let's only allow alphanumerics and basic punctuation for fun
        if (isalnum(input[i]) || input[i] == ' ' || input[i] == '.' || input[i] == ',' || input[i] == '?') {
            sanitized[sanitized_index++] = input[i];
        }
    }

    sanitized[sanitized_index] = '\0'; // Null terminate the string
    strcpy(input, sanitized);
}

// Function to get user input safely
void get_user_input(char* buffer, size_t size) {
    printf("Please enter your input (max %zu characters): ", size - 1);
    if (fgets(buffer, size, stdin) == NULL) {
        fprintf(stderr, "Error reading input!\n");
        exit(EXIT_FAILURE);
    }

    // Remove newline character if it exists
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
}

// Main function
int main() {
    char user_input[MAX_INPUT_LENGTH];

    printf("Welcome to the Ultimate Input Sanitizer!\n");
    printf("Your input will be processed with care and precision!\n\n");

    get_user_input(user_input, sizeof(user_input));

    printf("\nYou entered: '%s'\n", user_input);
    printf("Sanitizing your input...\n");

    sanitize_input(user_input);

    printf("Sanitized input: '%s'\n", user_input);
    printf("Thank you for using the Ultimate Input Sanitizer! Stay safe!\n");

    return 0;
}