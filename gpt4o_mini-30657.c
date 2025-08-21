//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to sanitize user input
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_LENGTH];
    int j = 0;

    // Iterate over each character in the input
    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_LENGTH; i++) {
        // Allow only alphanumeric characters and spaces
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
    strcpy(input, sanitized);
}

// Function to prompt user for input
void prompt_user_input(char *input) {
    printf("Enter input (max %d characters): ", MAX_INPUT_LENGTH - 1);
    fgets(input, MAX_INPUT_LENGTH, stdin);
    
    // Remove the newline character if present
    input[strcspn(input, "\n")] = 0;
}

// Function to display the sanitized input
void display_sanitized_input(const char *input) {
    printf("Sanitized input: '%s'\n", input);
}

int main() {
    char user_input[MAX_INPUT_LENGTH];

    // Prompt user for input
    prompt_user_input(user_input);
    
    // Sanitize the input
    sanitize_input(user_input);
    
    // Display the sanitized input
    display_sanitized_input(user_input);
    
    return 0;
}