//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 256

// Function to sanitize input
void sanitize_input(char *input) {
    char sanitized[BUFFER_SIZE];
    int j = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        // Skip control characters
        if (isprint(input[i])) {
            // Allow only printable characters
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
    strcpy(input, sanitized); // Copy sanitized input back
}

// Function to get user input and sanitize it
void get_user_input(char *input, size_t size) {
    printf("Enter a string (max %zu characters): ", size - 1);
    if (fgets(input, size, stdin) != NULL) {
        size_t len = strlen(input);
        // Remove the newline character if present
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
        sanitize_input(input);
    } else {
        fprintf(stderr, "Error reading input.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to check if the sanitized input meets certain criteria
int validate_input(const char *input) {
    // For example, we can check if the string length is acceptable
    if (strlen(input) < 1 || strlen(input) > 50) {
        fprintf(stderr, "Input length must be between 1 and 50 characters.\n");
        return 0;
    }
    return 1; // Valid input
}

int main() {
    char input[BUFFER_SIZE];

    get_user_input(input, sizeof(input));

    if (validate_input(input)) {
        printf("Sanitized input: '%s'\n", input);
    } else {
        fprintf(stderr, "Input validation failed.\n");
        exit(EXIT_FAILURE);
    }

    return 0;
}