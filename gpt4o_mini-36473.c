//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 256

// Function prototypes
void sanitize_input(char *input);
int is_valid_character(char c);
void display_sanitized_input(const char *input);
void get_input_from_user(char *buffer, size_t size);

int main() {
    char userInput[BUFFER_SIZE];

    printf("Welcome to the User Input Sanitizer!\n");
    printf("Please enter a string (max %d characters):\n", BUFFER_SIZE - 1);
    
    get_input_from_user(userInput, BUFFER_SIZE);
    
    sanitize_input(userInput);
    display_sanitized_input(userInput);

    return 0;
}

void get_input_from_user(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin) == NULL) {
        fprintf(stderr, "Error reading input. Exiting...\n");
        exit(EXIT_FAILURE);
    }
    
    // Remove newline character if present
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
}

void sanitize_input(char *input) {
    char sanitized[BUFFER_SIZE] = {0}; // Initialize sanitized array
    size_t index = 0;

    for (size_t i = 0; i < strlen(input); i++) {
        if (is_valid_character(input[i])) {
            if (index < BUFFER_SIZE - 1) { // Ensure we don't overflow
                sanitized[index++] = input[i];
            }
        }
    }
    
    sanitized[index] = '\0'; // Null-terminate the sanitized string
    strcpy(input, sanitized); // Copy the sanitized string back to input
}

int is_valid_character(char c) {
    // Define allowed characters: alphanumeric and punctuation
    return isalnum(c) || ispunct(c);
}

void display_sanitized_input(const char *input) {
    if (strlen(input) > 0) {
        printf("Your sanitized input is: \"%s\"\n", input);
    } else {
        printf("No valid input provided or input was sanitized to an empty string.\n");
    }
}