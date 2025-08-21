//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function prototypes
void sanitize_input(char *input);
int is_safe_char(char c);
void handle_special_characters(char *input);
void convert_to_lowercase(char *input);
void display_sanitized_output(const char *original, const char *sanitized);

// Structure to hold the input and its sanitized version
typedef struct {
    char original[MAX_INPUT_LENGTH];
    char sanitized[MAX_INPUT_LENGTH];
} InputData;

// Function to sanitize the user input
void sanitize_input(char *input) {
    char sanitized[MAX_INPUT_LENGTH] = {0};
    int index = 0;

    for (int i = 0; i < strlen(input) && index < MAX_INPUT_LENGTH - 1; i++) {
        if (is_safe_char(input[i])) {
            sanitized[index++] = input[i];
        }
    }
    sanitized[index] = '\0';

    // Handle specific scenarios such as special characters
    handle_special_characters(sanitized);

    // Convert the result to lowercase
    convert_to_lowercase(sanitized);
    strcpy(input, sanitized);
}

// Function to check if a character is safe to keep
int is_safe_char(char c) {
    return isalnum(c) || strchr(" _-@", c) != NULL; // Allow alphanumeric, space, underscore, hyphen, and at-sign
}

// Function to handle specific cases of input (e.g., converting multiple spaces to a single space)
void handle_special_characters(char *input) {
    char result[MAX_INPUT_LENGTH] = {0};
    int index = 0;
    int was_space = 0; // Flag to track if the last character was a space

    for (int i = 0; i < strlen(input); i++) {
        if (input[i] == ' ') {
            if (!was_space) { // Only add a space if the last character was not a space
                result[index++] = input[i];
                was_space = 1; // Update the flag
            }
        } else {
            result[index++] = input[i];
            was_space = 0; // Reset the flag
        }
    }
    
    result[index] = '\0'; // Null-terminate
    strcpy(input, result); // Update input with the processed result
}

// Function to convert input to lowercase
void convert_to_lowercase(char *input) {
    for (int i = 0; i < strlen(input); i++) {
        input[i] = tolower(input[i]);
    }
}

// Function to display original and sanitized output
void display_sanitized_output(const char *original, const char *sanitized) {
    printf("Original Input: %s\n", original);
    printf("Sanitized Output: %s\n", sanitized);
}

int main() {
    InputData inputData;
    
    printf("Welcome to the Whimsical Input Sanitizer!\n");
    printf("Please type something (max %d characters):\n", MAX_INPUT_LENGTH - 1);
    
    // Get user input
    if (fgets(inputData.original, sizeof(inputData.original), stdin) != NULL) {
        // Remove newline character from input if present
        size_t len = strlen(inputData.original);
        if (len > 0 && inputData.original[len - 1] == '\n') {
            inputData.original[len - 1] = '\0';
        }

        // Sanitize the input
        sanitize_input(inputData.original);

        // Copy sanitized input back to the structure
        strcpy(inputData.sanitized, inputData.original);

        // Display original and sanitized output
        display_sanitized_output(inputData.original, inputData.sanitized);
    } else {
        printf("An error occurred while reading input.\n");
    }

    return 0;
}