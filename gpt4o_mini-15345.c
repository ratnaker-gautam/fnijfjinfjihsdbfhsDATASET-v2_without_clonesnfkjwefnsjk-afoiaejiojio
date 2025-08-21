//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function declarations
void sanitize_input(char *input, char *sanitized_output);
int is_valid_char(char c);
void print_usage();

int main() {
    char input[MAX_INPUT_LENGTH];
    char sanitized_output[MAX_INPUT_LENGTH];

    print_usage();

    printf("Enter your input: ");
    if (fgets(input, MAX_INPUT_LENGTH, stdin) != NULL) {
        // Remove the newline character at the end if present
        size_t length = strlen(input);
        if (length > 0 && input[length - 1] == '\n') {
            input[length - 1] = '\0';
        }

        sanitize_input(input, sanitized_output);
        printf("Sanitized Output: %s\n", sanitized_output);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

// Function to sanitize input
void sanitize_input(char *input, char *sanitized_output) {
    int i, j = 0;
    size_t length = strlen(input);
    
    for (i = 0; i < length; i++) {
        if (is_valid_char(input[i])) {
            sanitized_output[j++] = input[i];
        }
    }
    sanitized_output[j] = '\0';
}

// Function to check if a character is valid
int is_valid_char(char c) {
    // Allow only alphanumeric characters and a few special characters
    return isalnum(c) || c == ' ' || c == '-' || c == '_' || c == '.' || c == '@';
}

// Function to print usage information
void print_usage() {
    printf("User Input Sanitizer Program\n");
    printf("Usage: This program will sanitize user input by removing unwanted characters.\n");
    printf("Allowed characters: Alphanumeric, space, hyphen, underscore, dot, and at symbol.\n");
    printf("Example of allowed input: Hello-World_123@example.com\n");
}