//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function Declarations
void sanitize_input(const char *input, char *output);
int is_valid_character(char c);
void print_sanitized_output(const char *output);

int main() {
    char input[MAX_INPUT_LENGTH];
    char sanitized_output[MAX_INPUT_LENGTH];

    printf("Welcome to the User Input Sanitizer!\n");
    printf("Please enter a string (up to %d characters): ", MAX_INPUT_LENGTH - 1);
    
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character if present
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        sanitize_input(input, sanitized_output);
        print_sanitized_output(sanitized_output);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

// Function to sanitize input by removing invalid characters
void sanitize_input(const char *input, char *output) {
    size_t out_index = 0;

    for (size_t i = 0; input[i] != '\0' && out_index < MAX_INPUT_LENGTH - 1; i++) {
        if (is_valid_character(input[i])) {
            output[out_index++] = input[i];
        }
    }

    output[out_index] = '\0';  // Null-terminate the sanitized output
}

// Function to check if a character is valid (alphanumeric or a space)
int is_valid_character(char c) {
    return isalnum(c) || isspace(c);
}

// Function to print the sanitized output
void print_sanitized_output(const char *output) {
    printf("Sanitized Output:\n");
    if (strlen(output) > 0) {
        printf("%s\n", output);
    } else {
        printf("No valid characters found.\n");
    }
}