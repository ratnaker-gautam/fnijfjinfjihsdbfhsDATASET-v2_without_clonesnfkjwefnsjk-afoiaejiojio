//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT 256

// Function to sanitize input by removing unwanted characters
void sanitize_input(const char *input, char *sanitized_output) {
    int j = 0; // Index for sanitized_output

    for (int i = 0; input[i] != '\0'; i++) {
        // Check if the character is alphanumeric or a space
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized_output[j++] = input[i]; // Copy valid character
        }
    }
    sanitized_output[j] = '\0'; // Null-terminate the string
}

// Function to display sanitized output to the user
void display_output(const char *sanitized_output) {
    if (strlen(sanitized_output) == 0) {
        printf("No valid input was provided.\n");
    } else {
        printf("Sanitized Output: '%s'\n", sanitized_output);
    }
}

// Function to prompt the user for input safely
void prompt_for_input(char *input) {
    printf("Please enter a string (max %d characters): ", MAX_INPUT - 1);
    fgets(input, MAX_INPUT, stdin); // Read input from the user

    // Remove the newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }
}

int main() {
    char user_input[MAX_INPUT];        // Buffer to hold user input
    char sanitized_output[MAX_INPUT];   // Buffer for sanitized output

    // Prompt user for input
    prompt_for_input(user_input);
    
    // Sanitize the input
    sanitize_input(user_input, sanitized_output);
    
    // Display the sanitized output
    display_output(sanitized_output);

    return 0;
}