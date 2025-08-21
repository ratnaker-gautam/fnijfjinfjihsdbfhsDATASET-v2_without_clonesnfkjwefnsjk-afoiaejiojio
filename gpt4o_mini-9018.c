//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function prototypes
void sanitize_input(char *input, char *output);
int is_valid_character(char c);

int main() {
    char raw_input[MAX_INPUT_LENGTH];
    char sanitized_input[MAX_INPUT_LENGTH];

    printf("Welcome to the Input Sanitizer Program!\n");
    printf("Please enter a string (max %d characters): ", MAX_INPUT_LENGTH - 1);
    
    if (fgets(raw_input, sizeof(raw_input), stdin) != NULL) {
        // Remove newline character from fgets input
        raw_input[strcspn(raw_input, "\n")] = 0;
        
        // Sanitize the input
        sanitize_input(raw_input, sanitized_input);
        
        // Output the results
        printf("Your sanitized input is: '%s'\n", sanitized_input);
    } else {
        fprintf(stderr, "Error reading input\n");
    }

    return 0;
}

// Function to sanitize input
void sanitize_input(char *input, char *output) {
    int j = 0; // Counter for output array
    
    // Iterate through each character in the input
    for (int i = 0; input[i] != '\0' && j < MAX_INPUT_LENGTH - 1; i++) {
        char c = input[i];

        // Check if the character is valid
        if (is_valid_character(c)) {
            output[j++] = c; // Add valid character to output array
        }
    }
    output[j] = '\0'; // Terminate sanitized output string
}

// Function to check if a character is valid
int is_valid_character(char c) {
    // Allow only alphanumeric characters, spaces, and basic punctuation
    return isalnum(c) || c == ' ' || c == '.' || c == ',' || c == '?' || c == '!';
}

// Additional function to handle errors gracefully
void handle_error(const char *error_message) {
    fprintf(stderr, "[ERROR] %s\n", error_message);
    exit(EXIT_FAILURE);
}

// Function to print instructions
void print_instructions() {
    printf("=== Input Sanitizer Instructions ===\n");
    printf("1. Enter a string containing letters, numbers, spaces, and basic punctuation.\n");
    printf("2. The program will remove any invalid characters and display the sanitized string.\n");
    printf("=====================================\n");
}