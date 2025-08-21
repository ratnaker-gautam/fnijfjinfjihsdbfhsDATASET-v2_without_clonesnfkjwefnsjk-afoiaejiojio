//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024

// Function to validate user input
int validate_input(char *input) {
    // Ensure input is not empty
    if (strlen(input) == 0) {
        return 0;
    }

    // Validate input for specific characters
    for (int i = 0; i < strlen(input); i++) {
        if (!isalnum(input[i]) && input[i] != ' ' && input[i] != '.' && input[i] != ',') {
            return 0;
        }
    }

    return 1;
}

// Function to sanitize user input
char *sanitize_input(char *input) {
    // Allocate memory for sanitized input
    char *sanitized_input = malloc(MAX_INPUT_SIZE);
    if (sanitized_input == NULL) {
        return NULL;
    }

    // Copy validated input to sanitized input
    int index = 0;
    for (int i = 0; i < strlen(input); i++) {
        if (isalnum(input[i]) || input[i] == ' ' || input[i] == '.' || input[i] == ',') {
            sanitized_input[index++] = input[i];
        }
    }

    // Terminate sanitized input string
    sanitized_input[index] = '\0';

    return sanitized_input;
}

int main() {
    char input[MAX_INPUT_SIZE];
    char *sanitized_input;

    printf("Enter your input: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Validate user input
    if (!validate_input(input)) {
        printf("Invalid input. Please enter alphanumeric characters, spaces, periods, or commas only.\n");
        return EXIT_FAILURE;
    }

    // Sanitize user input
    sanitized_input = sanitize_input(input);
    if (sanitized_input == NULL) {
        printf("Error allocating memory for sanitized input.\n");
        return EXIT_FAILURE;
    }

    // Print sanitized input
    printf("Sanitized input: %s\n", sanitized_input);

    // Free allocated memory
    free(sanitized_input);

    return EXIT_SUCCESS;
}