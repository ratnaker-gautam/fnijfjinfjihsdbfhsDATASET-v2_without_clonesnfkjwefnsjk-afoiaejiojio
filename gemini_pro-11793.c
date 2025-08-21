//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

// Define the maximum input length
#define MAX_INPUT_LENGTH 1024

// Define the regular expression pattern for allowed characters
#define ALLOWED_CHARACTERS_PATTERN "^[a-zA-Z0-9 _.-]+$"

// Function to validate input against a regular expression
int validate_input(char *input, char *pattern) {
    // Compile the regular expression
    regex_t regex;
    int compile_status = regcomp(&regex, pattern, REG_EXTENDED);
    if (compile_status != 0) {
        // Error compiling the regular expression
        return -1;
    }

    // Execute the regular expression against the input
    int match_status = regexec(&regex, input, 0, NULL, 0);

    // Free the compiled regular expression
    regfree(&regex);

    // Check the match status
    if (match_status == 0) {
        // Input matches the regular expression
        return 1;
    } else {
        // Input does not match the regular expression
        return 0;
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];

    // Prompt the user for input
    printf("Enter your input: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Remove the newline character from the input
    input[strcspn(input, "\n")] = 0;

    // Validate the input
    int validation_status = validate_input(input, ALLOWED_CHARACTERS_PATTERN);

    // Print the result
    if (validation_status == 1) {
        printf("Valid input\n");
    } else if (validation_status == 0) {
        printf("Invalid input\n");
    } else {
        printf("Error validating input\n");
    }

    return 0;
}