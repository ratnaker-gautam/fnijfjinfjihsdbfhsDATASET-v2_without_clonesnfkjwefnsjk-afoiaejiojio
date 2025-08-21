//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define INPUT_SIZE 1024

// Define a custom error code for invalid input
#define INVALID_INPUT -1

// Declare a function to sanitize user input
int sanitize_input(char *input, int input_size);

int main() {
    // Declare a buffer to store the user input
    char input[INPUT_SIZE];

    // Prompt the user for input
    printf("Enter your input: ");

    // Get the user input
    fgets(input, INPUT_SIZE, stdin);

    // Remove the newline character from the end of the input
    input[strcspn(input, "\n")] = 0;

    // Sanitize the user input
    int result = sanitize_input(input, INPUT_SIZE);

    // Check if the input was valid
    if (result == INVALID_INPUT) {
        printf("Invalid input. Please try again.\n");
        return EXIT_FAILURE;
    }

    // Print the sanitized input
    printf("Sanitized input: %s\n", input);

    return EXIT_SUCCESS;
}

// Define the function to sanitize user input
int sanitize_input(char *input, int input_size) {
    // Check if the input is empty
    if (strlen(input) == 0) {
        return INVALID_INPUT;
    }

    // Check if the input contains any invalid characters
    for (int i = 0; i < strlen(input); i++) {
        if (!isalnum(input[i]) && input[i] != ' ' && input[i] != '.' && input[i] != '_') {
            return INVALID_INPUT;
        }
    }

    // Check if the input is too long
    if (strlen(input) > input_size) {
        return INVALID_INPUT;
    }

    // The input is valid, so return 0
    return 0;
}