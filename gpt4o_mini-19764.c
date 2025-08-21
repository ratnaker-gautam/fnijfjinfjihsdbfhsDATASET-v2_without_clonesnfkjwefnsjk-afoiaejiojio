//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum size for user input
#define MAX_INPUT_SIZE 256

// Function to sanitize user input
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_SIZE];
    int j = 0; // Index for sanitized input

    // Loop through each character in input
    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_SIZE - 1; i++) {
        // Check for alphanumeric and allowed special characters
        if (isalnum(input[i]) || input[i] == '_' || input[i] == '-' || input[i] == '.') {
            sanitized[j++] = input[i]; // Add to sanitized output
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string

    // Copy sanitized string back to original input
    strncpy(input, sanitized, MAX_INPUT_SIZE);
}

// Function to read user input
void read_input(char *input) {
    printf("Enter a string (max %d characters): ", MAX_INPUT_SIZE - 1);
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Remove the newline character if present
    input[strcspn(input, "\n")] = '\0';
}

int main() {
    char user_input[MAX_INPUT_SIZE];

    // Prompt user for input
    read_input(user_input);
    
    // Display original input
    printf("Original Input: %s\n", user_input);
    
    // Sanitize the user input
    sanitize_input(user_input);
    
    // Display sanitized input
    printf("Sanitized Input: %s\n", user_input);

    // Example: Further processing of sanitized input (e.g., saving to a file)
    FILE *file = fopen("sanitized_output.txt", "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing.\n");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "Sanitized User Input: %s\n", user_input);
    fclose(file);

    printf("Sanitized input saved to sanitized_output.txt.\n");
    
    // End of program
    return 0;
}