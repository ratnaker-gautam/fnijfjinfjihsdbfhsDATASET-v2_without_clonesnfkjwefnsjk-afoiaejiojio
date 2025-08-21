//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 100
#define MAX_SANITIZED_LENGTH 100

// Function to sanitize user input by removing non-alphanumeric characters
void sanitize_input(const char *input, char *sanitized) {
    int index = 0;

    for (int i = 0; input[i] != '\0' && index < MAX_SANITIZED_LENGTH - 1; i++) {
        if (isalnum((unsigned char)input[i])) {
            sanitized[index++] = input[i];
        }
    }
    sanitized[index] = '\0';
}

// Function to prompt for user input and sanitize it
void get_sanitized_input(const char *prompt, char *sanitized_input) {
    char input[MAX_INPUT_LENGTH];

    printf("%s", prompt);
    fgets(input, sizeof(input), stdin);

    // Remove newline character from input if it exists
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    sanitize_input(input, sanitized_input);
}

// Function to demonstrate safe usage of sanitized input
void process_sanitized_input(const char *sanitized_input) {
    // For demonstration, we will count the number of characters
    printf("Sanitized Input: %s\n", sanitized_input);
    printf("Length of Sanitized Input: %lu\n", strlen(sanitized_input));

    // Additional processing could be done here, e.g., mathematical operations
    // As an example, let's treat the sanitized input as a numeric string
    // If it is purely numeric, convert to an integer
    char *endptr;
    long value = strtol(sanitized_input, &endptr, 10);

    // Check if conversion was successful
    if (*endptr == '\0' && sanitized_input != endptr) {
        printf("Numeric Value: %ld\n", value);
        printf("Value Squared: %ld\n", value * value);
    } else {
        printf("The sanitized input is not numeric.\n");
    }
}

int main() {
    char sanitized_input[MAX_SANITIZED_LENGTH];

    // Loop for multiple inputs
    for (int i = 0; i < 3; i++) {
        char prompt[MAX_INPUT_LENGTH];
        snprintf(prompt, sizeof(prompt), "Enter input #%d: ", i + 1);
        
        get_sanitized_input(prompt, sanitized_input);
        process_sanitized_input(sanitized_input);
        
        printf("\n");  // Print a newline for better readability
    }

    return 0;
}