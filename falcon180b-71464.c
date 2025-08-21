//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1024

/**
 * Sanitizes user input by removing any non-alphanumeric characters and 
 * converting all characters to lowercase.
 *
 * @param input The input string to sanitize.
 * @param input_length The length of the input string.
 * @return A pointer to a sanitized version of the input string, or NULL if 
 *         the input string is empty or contains only non-alphanumeric 
 *         characters.
 */
char* sanitize_input(char* input, int input_length) {
    char* sanitized_input = NULL;
    int sanitized_input_length = 0;

    // Remove non-alphanumeric characters from the input string
    for (int i = 0; i < input_length; i++) {
        if (isalnum(input[i])) {
            // Convert the character to lowercase
            input[i] = tolower(input[i]);
            sanitized_input_length++;
        }
    }

    // Allocate memory for the sanitized input string
    if (sanitized_input_length > 0) {
        sanitized_input = malloc(sanitized_input_length + 1);
        if (sanitized_input == NULL) {
            printf("Error: Could not allocate memory for sanitized input.\n");
            exit(1);
        }

        // Copy the sanitized characters to the sanitized input string
        for (int i = 0; i < sanitized_input_length; i++) {
            sanitized_input[i] = input[i];
        }
        sanitized_input[sanitized_input_length] = '\0';
    }

    return sanitized_input;
}

/**
 * Prompts the user for input and sanitizes it using the sanitize_input() 
 * function. The sanitized input is then printed to the console.
 */
void main() {
    char input[MAX_INPUT_LENGTH];
    printf("Enter some text:\n");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Remove the newline character from the input string
    input[strcspn(input, "\n")] = '\0';

    char* sanitized_input = sanitize_input(input, strlen(input));

    if (sanitized_input == NULL) {
        return;
    }

    printf("Sanitized input: %s\n", sanitized_input);
    free(sanitized_input);
}