//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define SANITIZED_LENGTH MAX_INPUT_LENGTH - 1

// Function to sanitize user input
void sanitize_input(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && j < SANITIZED_LENGTH; i++) {
        // Allow only printable characters and exclude control characters
        if (isprint(input[i])) {
            // Replace specific dangerous characters
            if (input[i] == '<') {
                output[j++] = '&';
                output[j++] = 'l';
                output[j++] = 't';
                output[j++] = ';';
            } else if (input[i] == '>') {
                output[j++] = '&';
                output[j++] = 'g';
                output[j++] = 't';
                output[j++] = ';';
            } else if (input[i] == '&') {
                output[j++] = '&';
                output[j++] = 'a';
                output[j++] = 'm';
                output[j++] = 'p';
                output[j++] = ';';
            } else {
                output[j++] = input[i];
            }
        }
    }
    output[j] = '\0'; // Null-terminate the sanitized string
}

int main() {
    char user_input[MAX_INPUT_LENGTH];
    char sanitized_output[SANITIZED_LENGTH + 1]; // Add an extra byte for null terminator

    printf("Welcome to the User Input Sanitizer!\n");
    printf("Please enter a string (max %d characters):\n", MAX_INPUT_LENGTH - 1);
    
    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        // Remove the newline character from input if present
        user_input[strcspn(user_input, "\n")] = '\0';

        printf("You entered: %s\n", user_input);

        // Sanitize the user input
        sanitize_input(user_input, sanitized_output);

        printf("Sanitized output: %s\n", sanitized_output);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}