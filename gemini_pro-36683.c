//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024

// Define a custom data type for storing sanitized user input.
typedef struct {
    char *input;
    int length;
    int capacity;
} sanitized_input_t;

// Create a new sanitized input object.
sanitized_input_t *sanitized_input_new() {
    sanitized_input_t *input = malloc(sizeof(sanitized_input_t));
    if (input == NULL) {
        return NULL;
    }

    input->input = malloc(MAX_INPUT_SIZE);
    if (input->input == NULL) {
        free(input);
        return NULL;
    }

    input->length = 0;
    input->capacity = MAX_INPUT_SIZE;

    return input;
}

// Free the memory allocated for a sanitized input object.
void sanitized_input_free(sanitized_input_t *input) {
    if (input != NULL) {
        free(input->input);
        free(input);
    }
}

// Get the sanitized input as a string.
char *sanitized_input_get_string(sanitized_input_t *input) {
    if (input == NULL) {
        return NULL;
    }

    return input->input;
}

// Get the length of the sanitized input.
int sanitized_input_get_length(sanitized_input_t *input) {
    if (input == NULL) {
        return -1;
    }

    return input->length;
}

// Sanitize a string by removing all non-alphanumeric characters.
void sanitize_string(char *input) {
    int i = 0;
    int j = 0;

    while (input[i] != '\0') {
        if (isalnum(input[i])) {
            input[j++] = input[i];
        }

        i++;
    }

    input[j] = '\0';
}

// Get user input and sanitize it.
sanitized_input_t *get_sanitized_input() {
    sanitized_input_t *input = sanitized_input_new();
    if (input == NULL) {
        return NULL;
    }

    // Get user input.
    printf("Enter your input: ");
    fgets(input->input, MAX_INPUT_SIZE, stdin);

    // Sanitize the user input.
    sanitize_string(input->input);

    // Update the length of the sanitized input.
    input->length = strlen(input->input);

    return input;
}

// Main function.
int main() {
    // Get user input and sanitize it.
    sanitized_input_t *input = get_sanitized_input();
    if (input == NULL) {
        fprintf(stderr, "Error: Could not get user input.\n");
        return EXIT_FAILURE;
    }

    // Print the sanitized input.
    printf("Sanitized input: %s\n", sanitized_input_get_string(input));

    // Free the memory allocated for the sanitized input.
    sanitized_input_free(input);

    return EXIT_SUCCESS;
}