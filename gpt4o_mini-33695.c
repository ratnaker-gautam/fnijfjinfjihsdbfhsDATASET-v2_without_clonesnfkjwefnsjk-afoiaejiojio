//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to sanitize user input
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_LENGTH];
    int pos = 0;

    // Iterate through each character in the input
    for (int i = 0; input[i] != '\0' && pos < MAX_INPUT_LENGTH - 1; i++) {
        char ch = input[i];

        // Allow alphanumeric characters, spaces, and basic punctuations
        if (isalnum(ch) || isspace(ch) || ch == '.' || ch == ',' || ch == '?' || ch == '!' || ch == '-') {
            sanitized[pos++] = ch;
        }
    }
    sanitized[pos] = '\0';

    // Copy sanitized string back to input
    strcpy(input, sanitized);
}

// Function to prompt user input
void prompt_user_input(char *buffer, size_t buffer_size) {
    printf("Please enter your input (max length %zu): ", buffer_size - 1);
    if (fgets(buffer, buffer_size, stdin) != NULL) {
        // Remove newline character from the end, if present
        buffer[strcspn(buffer, "\n")] = '\0';
    } else {
        fprintf(stderr, "Error reading input!\n");
        exit(EXIT_FAILURE);
    }
}

// Main function
int main() {
    char user_input[MAX_INPUT_LENGTH];

    // Prompt the user for input
    prompt_user_input(user_input, sizeof(user_input));
    
    // Sanitize the input
    sanitize_input(user_input);
    
    // Output the sanitized input
    printf("Sanitized Input: \"%s\"\n", user_input);

    // Demonstration of further processing
    if (strlen(user_input) > 0) {
        printf("Thank you for your valid input. Processing...\n");
        // Add any additional processing logic here
        // For the spirit of creativity let's just print it word by word
        char *token = strtok(user_input, " ");
        int word_count = 0;
        while (token != NULL) {
            printf("Word %d: %s\n", ++word_count, token);
            token = strtok(NULL, " ");
        }
    } else {
        printf("No valid input provided. Please try again!\n");
    }

    return 0;
}