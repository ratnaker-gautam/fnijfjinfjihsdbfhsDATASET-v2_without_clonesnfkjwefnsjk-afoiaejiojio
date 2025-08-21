//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024

// Function to sanitize user input
char *sanitize_input(char *input)
{
    // Allocate memory for the sanitized input
    char *sanitized_input = malloc(MAX_INPUT_SIZE);
    if (sanitized_input == NULL)
    {
        fprintf(stderr, "Error: could not allocate memory for sanitized input.\n");
        return NULL;
    }

    // Copy the input to the sanitized input
    strcpy(sanitized_input, input);

    // Convert all alphabetic characters to lowercase
    for (int i = 0; sanitized_input[i] != '\0'; i++)
    {
        sanitized_input[i] = tolower(sanitized_input[i]);
    }

    // Remove all non-alphanumeric characters
    char *ptr = sanitized_input;
    while (*ptr != '\0')
    {
        if (!isalnum(*ptr))
        {
            *ptr = '_';
        }
        ptr++;
    }

    // Return the sanitized input
    return sanitized_input;
}

int main()
{
    // Get user input
    char input[MAX_INPUT_SIZE];
    printf("Enter your input: ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Sanitize the user input
    char *sanitized_input = sanitize_input(input);
    if (sanitized_input == NULL)
    {
        fprintf(stderr, "Error: could not sanitize input.\n");
        return EXIT_FAILURE;
    }

    // Print the sanitized input
    printf("Sanitized input: %s\n", sanitized_input);

    // Free the memory allocated for the sanitized input
    free(sanitized_input);

    return EXIT_SUCCESS;
}