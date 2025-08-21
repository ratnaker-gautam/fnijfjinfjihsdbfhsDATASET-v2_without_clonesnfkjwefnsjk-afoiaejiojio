//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 256

// Function to check if character is safe
int is_safe_char(char c) {
    return isalnum(c) || c == ' '; // Allow alphanumeric characters and spaces
}

// Function to sanitize the input
void sanitize_input(const char *input, char *sanitized) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && j < MAX_LEN - 1; i++) {
        // Only copy safe characters
        if (is_safe_char(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
}

// The mystical tale of input sanitization
void user_input_sanitizer_tale() {
    printf("Once upon a time in the kingdom of DataLand...\n");
    printf("A brave programmer sought to cleanse the tainted user input.\n");
    
    char user_input[MAX_LEN];
    char sanitized[MAX_LEN];

    printf("Enter your spell (input): ");
    fgets(user_input, sizeof(user_input), stdin); // Safely fetch user input

    // Remove the trailing newline character
    user_input[strcspn(user_input, "\n")] = 0;

    // Sanitize the input and tell the tale
    printf("With a wave of their hand, the programmer began the cleansing...\n");
    sanitize_input(user_input, sanitized);

    printf("The purified spell is: '%s'\n", sanitized);
    printf("And so the programmer lived happily ever after, free from malicious input!\n");
}

int main() {
    printf("Welcome to the Input Sanitization Adventure!\n");
    printf("Within this program, we shall embark on a journey to filter harmful characters...\n");
    
    user_input_sanitizer_tale();

    return 0;
}