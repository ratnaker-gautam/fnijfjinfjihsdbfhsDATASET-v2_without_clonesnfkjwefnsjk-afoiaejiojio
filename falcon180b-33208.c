//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 100

int main(int argc, char *argv[]) {
    char input_buffer[MAX_INPUT_SIZE];
    char sanitized_buffer[MAX_INPUT_SIZE];
    int buffer_size;
    int sanitized_buffer_size;

    printf("Welcome to the C User Input Sanitizer!\n");
    printf("Please enter some input to sanitize:\n");

    // Read in user input
    if (fgets(input_buffer, MAX_INPUT_SIZE, stdin) == NULL) {
        printf("Error: Failed to read input.\n");
        return 1;
    }

    // Get buffer size
    buffer_size = strlen(input_buffer);

    // Sanitize input
    sanitized_buffer_size = sanitize_input(input_buffer, buffer_size, sanitized_buffer);

    // Print sanitized input
    printf("Sanitized input:\n%s\n", sanitized_buffer);

    return 0;
}

// Sanitizes input by removing any non-alphanumeric characters and limiting the length to 100 characters
int sanitize_input(char *input, int input_size, char *output) {
    int i, j;
    int output_size = 0;
    char sanitized_input[MAX_INPUT_SIZE];

    // Remove non-alphanumeric characters
    for (i = 0, j = 0; i < input_size; i++) {
        if (isalnum(input[i])) {
            sanitized_input[j++] = input[i];
        }
    }
    sanitized_input[j] = '\0';

    // Limit length to 100 characters
    if (strlen(sanitized_input) > MAX_INPUT_SIZE) {
        sanitized_input[MAX_INPUT_SIZE - 1] = '\0';
    }

    // Copy sanitized input to output buffer
    strcpy(output, sanitized_input);

    // Return sanitized input size
    return strlen(sanitized_input);
}