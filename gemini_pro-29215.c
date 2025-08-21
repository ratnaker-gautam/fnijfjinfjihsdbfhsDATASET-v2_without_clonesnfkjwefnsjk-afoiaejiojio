//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024

// Function to sanitize user input
char* sanitize_input(char* input) {
    // Allocate memory for the sanitized input
    char* sanitized_input = malloc(MAX_INPUT_SIZE);
    if (sanitized_input == NULL) {
        perror("malloc");
        return NULL;
    }

    // Copy the input into the sanitized input buffer
    strcpy(sanitized_input, input);

    // Loop through the sanitized input and replace any invalid characters with a space
    for (int i = 0; i < strlen(sanitized_input); i++) {
        if (!isprint(sanitized_input[i])) {
            sanitized_input[i] = ' ';
        }
    }

    // Return the sanitized input
    return sanitized_input;
}

int main() {
    // Prompt the user for input
    printf("Enter your input: ");

    // Read the user's input
    char input[MAX_INPUT_SIZE];
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Sanitize the user's input
    char* sanitized_input = sanitize_input(input);
    if (sanitized_input == NULL) {
        return EXIT_FAILURE;
    }

    // Print the sanitized input
    printf("Sanitized input: %s\n", sanitized_input);

    // Free the memory allocated for the sanitized input
    free(sanitized_input);

    return EXIT_SUCCESS;
}