//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 1024

// Function to sanitize user input
char *sanitize_input(char *input) {
    // Allocate memory for the sanitized input
    char *sanitized_input = (char *)malloc(sizeof(char) * MAX_INPUT_LENGTH);
    if (sanitized_input == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for sanitized input.\n");
        return NULL;
    }

    // Initialize the sanitized input to an empty string
    sanitized_input[0] = '\0';

    // Iterate over the input string and sanitize each character
    int i = 0;
    while (input[i] != '\0') {
        // Check if the character is valid
        if (isalnum(input[i]) || isspace(input[i])) {
            // If the character is valid, add it to the sanitized input
            strcat(sanitized_input, &input[i]);
        } else {
            // If the character is not valid, replace it with a space
            strcat(sanitized_input, " ");
        }
        i++;
    }

    // Return the sanitized input
    return sanitized_input;
}

// Main function
int main() {
    // Get user input
    char input[MAX_INPUT_LENGTH];
    printf("Enter your input: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Sanitize the user input
    char *sanitized_input = sanitize_input(input);
    if (sanitized_input == NULL) {
        return 1;
    }

    // Print the sanitized input
    printf("Sanitized input: %s\n", sanitized_input);

    // Free the memory allocated for the sanitized input
    free(sanitized_input);

    return 0;
}