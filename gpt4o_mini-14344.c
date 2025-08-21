//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function prototypes
void sanitize_input(const char* input, char* sanitized_output);
int is_safe_character(char c);
void display_sanitized_result(const char* sanitized_input);

int main() {
    char user_input[MAX_INPUT_LENGTH];
    char sanitized_input[MAX_INPUT_LENGTH];

    // Prompt the user for input
    printf("Please enter a string (max %d characters):\n", MAX_INPUT_LENGTH - 1);
    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        // Remove the newline character if present
        user_input[strcspn(user_input, "\n")] = 0;

        // Sanitize the input
        sanitize_input(user_input, sanitized_input);

        // Display the sanitized result
        display_sanitized_result(sanitized_input);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

// Function to sanitize the user input
void sanitize_input(const char* input, char* sanitized_output) {
    int i, j = 0;
    int length = strlen(input);

    // Iterate through each character in the input
    for (i = 0; i < length && j < MAX_INPUT_LENGTH - 1; i++) {
        if (is_safe_character(input[i])) {
            sanitized_output[j++] = input[i]; // Add to output if safe
        } else {
            // Replace unsafe characters with a placeholder
            sanitized_output[j++] = '?';
        }
    }
    sanitized_output[j] = '\0'; // Null terminate the sanitized output
}

// Function to check if a character is safe
int is_safe_character(char c) {
    // Define what characters are considered safe
    return isalnum(c) || isspace(c) || c == '-' || c == '_' || c == '.'; 
}

// Function to display sanitized output
void display_sanitized_result(const char* sanitized_input) {
    printf("Sanitized Output:\n");
    printf("%s\n", sanitized_input);

    // Additional output to show the length of sanitized string
    printf("Length of sanitized string: %lu\n", strlen(sanitized_input));
}