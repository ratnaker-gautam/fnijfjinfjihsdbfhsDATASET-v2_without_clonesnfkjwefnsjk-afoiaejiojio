//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

// Function to sanitize input by removing unwanted characters
void sanitize_input(char *input, char *sanitized) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i]) || isspace(input[i])) {
            sanitized[j++] = input[i];
        }
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
}

// Function to check if the input string is empty after sanitization
bool is_empty_after_sanitization(char *sanitized) {
    return sanitized[0] == '\0';
}

// Function to display usage instructions
void display_usage() {
    printf("Welcome to the Input Sanitizer!\n");
    printf("You can enter alphanumeric characters and spaces.\n");
    printf("All other characters will be removed.\n");
    printf("Please type your input below (type \"exit\" to quit):\n");
}

int main() {
    char input[MAX_INPUT_SIZE];
    char sanitized[MAX_INPUT_SIZE];

    display_usage();

    while (true) {
        printf("> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            perror("Error reading input");
            continue;
        }

        // Remove the newline character if present
        input[strcspn(input, "\n")] = '\0';

        // Check if user wants to exit
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Input Sanitizer. Goodbye!\n");
            break;
        }

        sanitize_input(input, sanitized);

        if (is_empty_after_sanitization(sanitized)) {
            printf("Sanitized input is empty. Please try again.\n");
        } else {
            printf(" sanitized Input: '%s'\n", sanitized);
        }
    }

    return 0;
}