//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum input length
#define MAX_INPUT_LENGTH 1024

// Declare the input buffer
char input[MAX_INPUT_LENGTH];

// Declare the sanitizer function
void sanitize(char* input);

int main() {
    // Prompt the user for input
    printf("Please enter your input: ");

    // Read the user's input
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Sanitize the user's input
    sanitize(input);

    // Print the sanitized input
    printf("Your sanitized input is: %s", input);

    return 0;
}

// Define the sanitizer function
void sanitize(char* input) {
    // Remove any leading whitespace
    while (*input == ' ') {
        input++;
    }

    // Remove any trailing whitespace
    size_t length = strlen(input);
    while (length > 0 && input[length - 1] == ' ') {
        length--;
    }
    input[length] = '\0';

    // Replace any non-alphanumeric characters with spaces
    for (size_t i = 0; i < length; i++) {
        if (!isalnum(input[i])) {
            input[i] = ' ';
        }
    }

    // Convert the input to lowercase
    for (size_t i = 0; i < length; i++) {
        input[i] = tolower(input[i]);
    }
}