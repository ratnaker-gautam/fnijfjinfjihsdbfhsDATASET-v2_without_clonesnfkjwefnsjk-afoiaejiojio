//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LEN 1024

// Function to sanitize user input
char* sanitize_input(char* input) {
    // Allocate memory for the sanitized input
    char* sanitized_input = malloc(MAX_INPUT_LEN);
    if (sanitized_input == NULL) {
        return NULL;
    }

    // Initialize the sanitized input to an empty string
    sanitized_input[0] = '\0';

    // Loop through the input string
    int i = 0;
    while (input[i] != '\0') {
        // Check if the current character is a valid character
        if (isalpha(input[i]) || isdigit(input[i]) || isspace(input[i])) {
            // Append the current character to the sanitized input
            strncat(sanitized_input, &input[i], 1);
        }

        // Increment the index
        i++;
    }

    // Return the sanitized input
    return sanitized_input;
}

// Main function
int main() {
    // Get user input
    char input[MAX_INPUT_LEN];
    printf("Enter input: ");
    fgets(input, MAX_INPUT_LEN, stdin);

    // Sanitize the user input
    char* sanitized_input = sanitize_input(input);
    if (sanitized_input == NULL) {
        printf("Error: Could not sanitize input.\n");
        return EXIT_FAILURE;
    }

    // Print the sanitized input
    printf("Sanitized input: %s\n", sanitized_input);

    // Free the memory allocated for the sanitized input
    free(sanitized_input);

    return EXIT_SUCCESS;
}