//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function Prototypes
void sanitize_input(char *input, char *output);
int is_valid_character(char c);

int main() {
    char user_input[MAX_INPUT_LENGTH];
    char sanitized_input[MAX_INPUT_LENGTH];

    printf("Welcome to the User Input Sanitizer Program!\n");
    printf("Please enter your input (maximum of %d characters): \n", MAX_INPUT_LENGTH - 1);

    // Reading user input
    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        // Remove newline character if present
        user_input[strcspn(user_input, "\n")] = 0;

        // Sanitizing the input
        sanitize_input(user_input, sanitized_input);

        // Output the sanitized input
        printf("Sanitized Input: \"%s\"\n", sanitized_input);
    } else {
        printf("An error occurred while reading input.\n");
    }

    return 0;
}

// Function to sanitize the input string and store it in output
void sanitize_input(char *input, char *output) {
    int i = 0, j = 0;
    int length = strlen(input);

    for (i = 0; i < length; i++) {
        if (is_valid_character(input[i])) {
            output[j++] = input[i];
        }
    }
    output[j] = '\0'; // Null terminate the sanitized string
}

// Function to determine if a character is valid (alphanumeric and some punctuation)
int is_valid_character(char c) {
    return (isalnum(c) || c == ' ' || c == '.' || c == ',' || c == '-' || c == '_');
}