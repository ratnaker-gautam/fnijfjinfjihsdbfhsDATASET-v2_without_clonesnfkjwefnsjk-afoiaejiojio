//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

// Function to sanitize a string input by removing non-alphanumeric characters
void sanitize_input(const char *input, char *sanitized_output) {
    int index = 0;
    for (int i = 0; input[i] != '\0' && index < MAX_INPUT_SIZE - 1; i++) {
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized_output[index++] = input[i];
        }
    }
    sanitized_output[index] = '\0'; // Null terminator for the sanitized string
}

// Function to get user input safely
void get_user_input(char *buffer, size_t size) {
    printf("Enter your input: ");
    if (fgets(buffer, size, stdin) == NULL) {
        fprintf(stderr, "Error reading input.\n");
        exit(EXIT_FAILURE);
    }
    // Remove trailing newline character if present
    buffer[strcspn(buffer, "\n")] = '\0';
}

// Function to display the sanitized input
void display_sanitized_input(const char *sanitized_output) {
    printf("Sanitized Input: \"%s\"\n", sanitized_output);
}

int main() {
    char user_input[MAX_INPUT_SIZE];
    char sanitized_output[MAX_INPUT_SIZE];

    // Step 1: Get user input
    get_user_input(user_input, sizeof(user_input));

    // Step 2: Sanitize the input
    sanitize_input(user_input, sanitized_output);

    // Step 3: Display the sanitized input
    display_sanitized_input(sanitized_output);

    // Additional feature: Count and display alphanumeric character count
    int count = 0;
    for (int i = 0; sanitized_output[i] != '\0'; i++) {
        if (isalnum(sanitized_output[i])) {
            count++;
        }
    }
    printf("Alphanumeric Character Count: %d\n", count);

    // Feature: Reverse the sanitized input
    int len = strlen(sanitized_output);
    char reversed_output[MAX_INPUT_SIZE];
    for (int i = 0; i < len; i++) {
        reversed_output[i] = sanitized_output[len - 1 - i];
    }
    reversed_output[len] = '\0'; // Null terminator for reversed string

    // Display the reversed output
    printf("Reversed Sanitized Input: \"%s\"\n", reversed_output);

    // Bonus: Convert sanitized input to uppercase
    char upper_output[MAX_INPUT_SIZE];
    for (int i = 0; sanitized_output[i] != '\0'; i++) {
        upper_output[i] = toupper(sanitized_output[i]);
    }
    upper_output[len] = '\0'; // Null terminator for upper case string

    // Display the upper case output
    printf("Uppercase Sanitized Input: \"%s\"\n", upper_output);

    // End of the program
    return EXIT_SUCCESS;
}