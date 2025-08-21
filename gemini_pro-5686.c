//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024

int main() {
    char input[MAX_INPUT_SIZE];
    char sanitized_input[MAX_INPUT_SIZE];
    int input_length;
    int i;

    // Get user input
    printf("Enter your input: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Remove leading and trailing whitespace
    input_length = strlen(input);
    for (i = 0; i < input_length; i++) {
        if (!isspace(input[i])) {
            break;
        }
    }
    if (i == input_length) {
        printf("Invalid input: Empty string\n");
        return EXIT_FAILURE;
    }
    for (i = input_length - 1; i >= 0; i--) {
        if (!isspace(input[i])) {
            break;
        }
    }
    input_length = i + 1;
    strncpy(sanitized_input, input + i, input_length);
    sanitized_input[input_length] = '\0';

    // Check for illegal characters
    for (i = 0; i < input_length; i++) {
        if (!isalnum(sanitized_input[i]) && sanitized_input[i] != '_' && sanitized_input[i] != '.') {
            printf("Invalid input: Illegal character '%c'\n", sanitized_input[i]);
            return EXIT_FAILURE;
        }
    }

    // Check for leading or trailing underscores or periods
    if (sanitized_input[0] == '_' || sanitized_input[0] == '.' || sanitized_input[input_length - 1] == '_' || sanitized_input[input_length - 1] == '.') {
        printf("Invalid input: Leading or trailing underscores or periods\n");
        return EXIT_FAILURE;
    }

    // Check for consecutive underscores or periods
    for (i = 0; i < input_length - 1; i++) {
        if (sanitized_input[i] == '_' && sanitized_input[i + 1] == '_' || sanitized_input[i] == '.' && sanitized_input[i + 1] == '.') {
            printf("Invalid input: Consecutive underscores or periods\n");
            return EXIT_FAILURE;
        }
    }

    // Print sanitized input
    printf("Sanitized input: %s\n", sanitized_input);

    return EXIT_SUCCESS;
}