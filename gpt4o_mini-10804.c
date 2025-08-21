//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to sanitize the input string
void sanitize_input(char *input) {
    char *ptr = input;
    char *clean_ptr = input;

    while (*ptr) {
        // Check for alphanumeric characters and some basic punctuations
        if (isalnum((unsigned char)*ptr) || *ptr == ' ' || *ptr == '-' || *ptr == '_' || *ptr == '.') {
            *clean_ptr++ = *ptr;  // Keep it
        }
        ptr++;
    }
    *clean_ptr = '\0';  // Null terminate the sanitized string
}

// Function to get user input safely
void get_user_input(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';  // Remove trailing newline character
    } else {
        fprintf(stderr, "Error reading input!\n");
        exit(1);
    }
}

// Function to display the output
void display_output(const char *sanitized_input) {
    printf("Sanitized input: %s\n", sanitized_input);
}

// Main function to tie everything together
int main() {
    char user_input[MAX_INPUT_LENGTH];

    printf("Enter a string (max %d characters): ", MAX_INPUT_LENGTH - 1);
    get_user_input(user_input, sizeof(user_input));

    printf("Original input: %s\n", user_input);

    // Sanitize the user input
    sanitize_input(user_input);

    // Display the sanitized result
    display_output(user_input);

    return 0;
}