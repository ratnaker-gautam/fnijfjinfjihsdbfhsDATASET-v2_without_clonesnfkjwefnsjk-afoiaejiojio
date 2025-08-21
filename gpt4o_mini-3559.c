//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function prototypes
void sanitize_input(const char *input, char *output);
int is_valid_char(char c);

int main() {
    char raw_input[MAX_INPUT_LENGTH];
    char sanitized_input[MAX_INPUT_LENGTH];

    printf("Welcome to the User Input Sanitizer!\n");
    printf("Please enter a string (max %d characters): ", MAX_INPUT_LENGTH - 1);
    
    // Use fgets to safely get user input
    if (fgets(raw_input, sizeof(raw_input), stdin) != NULL) {
        // Remove the newline character if present
        raw_input[strcspn(raw_input, "\n")] = '\0';
        
        // Sanitize the input
        sanitize_input(raw_input, sanitized_input);
        
        printf("Sanitized input: %s\n", sanitized_input);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}

// Function to sanitize user input
void sanitize_input(const char *input, char *output) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_LENGTH - 1; i++) {
        if (is_valid_char(input[i])) {
            output[j++] = input[i]; // Copy valid character
        }
    }
    output[j] = '\0'; // Null-terminate the sanitized string
}

// Function to check if a character is valid
int is_valid_char(char c) {
    // Allow letters, numbers, spaces, and basic punctuation
    return (isalnum(c) || isspace(c) || c == '.' || c == ',' || c == '?' || c == '!' || c == '\'' || c == '\"');
}