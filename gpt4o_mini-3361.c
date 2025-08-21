//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100

// Function to sanitize user input
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_LENGTH];
    int j = 0;
    
    // Iterate through the input string
    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_LENGTH - 1; i++) {
        // Allow only alphanumeric characters and spaces
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i];
        } else {
            // Replace invalid characters with an underscore
            sanitized[j++] = '_';
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
    
    // Copy sanitized content back to the original input buffer
    strcpy(input, sanitized);
}

// Function to get user input
void get_user_input(char *prompt, char *input) {
    printf("%s", prompt);
    fgets(input, MAX_INPUT_LENGTH, stdin);
    
    // Remove the newline character if it exists
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    sanitize_input(input);
}

int main() {
    char user_input[MAX_INPUT_LENGTH];
    
    printf("Welcome to the Input Sanitizer!\n");
    
    // Get user input with sanitization
    get_user_input("Please enter some data: ", user_input);
    
    printf("You entered: %s\n", user_input);
    
    // Simulate processing the sanitized input
    printf("Processing sanitized input...\n");
    
    // Example of simple processing: Count words
    char *token = strtok(user_input, " ");
    int word_count = 0;
    
    while (token != NULL) {
        word_count++;
        token = strtok(NULL, " ");
    }
    
    printf("The sanitized input has %d words.\n", word_count);
    
    // Additional processing example
    printf("Reversing the sanitized input...\n");
    char reversed[MAX_INPUT_LENGTH];
    
    // Reverse the sanitized input
    for (int i = 0; i < strlen(user_input); i++) {
        reversed[i] = user_input[strlen(user_input) - 1 - i];
    }
    reversed[strlen(user_input)] = '\0'; // Null-terminate the reversed string
    
    printf("Reversed sanitized input: %s\n", reversed);
    
    // Final message
    printf("Thank you for using the Input Sanitizer!\n");
    
    return 0;
}