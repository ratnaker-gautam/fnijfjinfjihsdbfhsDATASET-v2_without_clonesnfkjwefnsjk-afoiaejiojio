//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to sanitize user input
char *sanitize_input(char *input) {
    int i = 0, j = 0;
    char *output = malloc(MAX_LENGTH * sizeof(char));

    if (output == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    // Loop through each character in the input string
    for (; input[i] != '\0'; i++) {
        // Filter out non-alphanumeric characters, except for whitespaces and quotes
        if (!isalnum(input[i]) && input[i] != ' ' && input[i] != '\'' && input[i] != '\"') {
            continue;
        }

        // Copy the character to the output string
        output[j++] = input[i];
    }

    // Null-terminate the output string
    output[j] = '\0';

    return output;
}

int main() {
    char input[MAX_LENGTH];
    char *sanitized_input;

    printf("Welcome to The Enchanted Library! Please enter a spell or incantation:\n");
    fgets(input, MAX_LENGTH, stdin);

    // Sanitize user input
    sanitized_input = sanitize_input(input);

    printf("You entered: %s\n", sanitized_input);

    // Free memory allocated for sanitized input
    free(sanitized_input);

    return 0;
}