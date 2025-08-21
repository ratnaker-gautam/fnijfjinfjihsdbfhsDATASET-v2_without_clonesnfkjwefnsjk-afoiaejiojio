//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to sanitize input
void sanitize_input(const char *input, char *output) {
    int index = 0;
    while (*input) {
        // Check if the character is alphanumeric
        if (isalnum((unsigned char)*input)) {
            output[index++] = *input;
        }
        input++;
    }
    output[index] = '\0'; // Null terminate the sanitized string
}

// Function to read user input with a specified length
void read_user_input(char *buffer, size_t length) {
    printf("Enter your input (up to %zu characters): ", length - 1);
    if (fgets(buffer, length, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline character if present
    } else {
        fprintf(stderr, "Error reading input.\n");
        exit(EXIT_FAILURE);
    }
}

// Main function
int main() {
    char raw_input[MAX_INPUT_LENGTH];
    char sanitized_input[MAX_INPUT_LENGTH];

    // Read user input
    read_user_input(raw_input, sizeof(raw_input));

    // Sanitize the input
    sanitize_input(raw_input, sanitized_input);

    // Display the sanitized input
    printf("Sanitized input: %s\n", sanitized_input);

    // Check if the input was sanitized properly
    if (strcmp(raw_input, sanitized_input) != 0) {
        printf("Note: Some unwanted characters were removed from your input.\n");
    } else {
        printf("Your input is clean and contains only alphanumeric characters.\n");
    }

    // Additional feature: Count occurrences of each character
    int count[256] = {0}; // Array to store character counts
    for (int i = 0; sanitized_input[i] != '\0'; i++) {
        count[(unsigned char)sanitized_input[i]]++;
    }

    // Display character counts
    printf("Character counts in sanitized input:\n");
    for (int i = 0; i < 256; i++) {
        if (count[i] > 0) {
            printf("%c: %d\n", (char)i, count[i]);
        }
    }

    // Bonus: Create a lowercase version of the sanitized input
    char lowercase_input[MAX_INPUT_LENGTH];
    for (int i = 0; sanitized_input[i] != '\0'; i++) {
        lowercase_input[i] = tolower((unsigned char)sanitized_input[i]);
    }
    lowercase_input[strlen(sanitized_input)] = '\0'; // Null terminate

    // Display the lowercase sanitized input
    printf("Lowercase version: %s\n", lowercase_input);

    // Provide feedback on original input length
    printf("Original input length: %lu\n", strlen(raw_input));
    printf("Sanitized input length: %lu\n", strlen(sanitized_input));

    // Exit the program
    return 0;
}