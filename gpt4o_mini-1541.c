//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function prototypes
void get_input(char *input, size_t size);
void sanitize_input(const char *input, char *sanitized_output);
void print_output(const char *sanitized_output);

// Main program function
int main() {
    char user_input[MAX_LENGTH];
    char sanitized_output[MAX_LENGTH];

    // Get input from user
    get_input(user_input, sizeof(user_input));

    // Sanitize the input
    sanitize_input(user_input, sanitized_output);

    // Print the sanitized output
    print_output(sanitized_output);

    return 0;
}

// Function to get user input
void get_input(char *input, size_t size) {
    printf("Enter a string (max %zu characters): ", size - 1);
    if (fgets(input, size, stdin) != NULL) {
        // Remove the newline character if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
    } else {
        fprintf(stderr, "Error reading input.\n");
        exit(EXIT_FAILURE);
    }
}

// Function to sanitize the input
void sanitize_input(const char *input, char *sanitized_output) {
    size_t j = 0;

    for (size_t i = 0; i < strlen(input); i++) {
        // Allow only alphanumeric characters and spaces
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized_output[j++] = input[i];
        }
    }
    sanitized_output[j] = '\0';  // Null-terminate sanitized string
}

// Function to print the output
void print_output(const char *sanitized_output) {
    printf("Sanitized output: '%s'\n", sanitized_output);
}