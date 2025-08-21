//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define MAX_SANITIZED_SIZE 256

// Function prototypes
void sanitize_input(const char *input, char *sanitized_output);
int is_valid_character(char c);
void display_menu();
void process_input();
void print_sanitized_output(const char *output);

// A simple input sanitizer tailored to ensure clean outputs
int main() {
    printf("Welcome to the Input Sanitizer Program!\n");
    printf("Follow the instructions to input your data.\n");
    
    // Continuously prompt user until they choose to exit
    while (1) {
        process_input();
    }
    
    return 0;
}

// Function to process user input
void process_input() {
    char user_input[MAX_INPUT_SIZE];
    char sanitized_output[MAX_SANITIZED_SIZE];

    display_menu();
    
    // Accept input from the user
    printf("Enter your data (or type 'exit' to quit): ");
    if (fgets(user_input, sizeof(user_input), stdin) == NULL) {
        perror("Error reading input");
        return;
    }

    // Remove trailing newline character from the input
    size_t length = strlen(user_input);
    if (length > 0 && user_input[length - 1] == '\n') {
        user_input[length - 1] = '\0';
    }

    // Check if the user wants to exit
    if (strcmp(user_input, "exit") == 0) {
        printf("Exiting program. Goodbye!\n");
        exit(0);
    }

    // Sanitize the input and display the result
    sanitize_input(user_input, sanitized_output);
    print_sanitized_output(sanitized_output);
}

// Display the command menu to the user
void display_menu() {
    printf("\n----- Menu -----\n");
    printf("1. Enter a string\n");
    printf("2. Type 'exit' to quit\n");
    printf("----------------\n");
}

// Function to sanitize input
void sanitize_input(const char *input, char *sanitized_output) {
    int idx = 0;

    // Process each character from the input
    for (size_t i = 0; i < strlen(input); i++) {
        if (is_valid_character(input[i])) {
            sanitized_output[idx++] = input[i];
        }
    }
    
    // Null-terminate the sanitized output
    sanitized_output[idx] = '\0';
}

// Function to validate whether a character is acceptable
int is_valid_character(char c) {
    // Accept letters, digits, spaces, and basic punctuation
    return (isalnum(c) || isspace(c) || c == '.' || c == ',' || c == '?' || c == '!');
}

// Function to print the sanitized output
void print_sanitized_output(const char *output) {
    printf("\nSanitized Output:\n");
    if (strlen(output) == 0) {
        printf("No valid characters found!\n");
    } else {
        printf("%s\n", output);
    }
}