//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256

void sanitize_input(char *input, char *output) {
    size_t j = 0;

    for (size_t i = 0; i < strlen(input); i++) {
        // Allow only alphanumeric characters and special characters like _, -, and space
        if (isalnum(input[i]) || input[i] == '_' || input[i] == '-' || input[i] == ' ') {
            output[j++] = input[i];
        }
    }
    output[j] = '\0'; // Null-terminate sanitized string
}

void display_welcome_message() {
    printf("Welcome to the C Input Sanitizer!\n");
    printf("Please enter your text (sanitized for security):\n");
}

void prompt_for_input(char *buffer) {
    printf("Input: ");
    if (fgets(buffer, MAX_INPUT_SIZE, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline character
    }
}

void print_sanitized_output(const char *sanitized_output) {
    printf("Sanitized Output: %s\n", sanitized_output);
}

void run_sanitizer() {
    char input[MAX_INPUT_SIZE];
    char sanitized_output[MAX_INPUT_SIZE];

    display_welcome_message();
    while (1) {
        prompt_for_input(input);
        
        // Exit condition: user types 'exit'
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the Input Sanitizer. Goodbye!\n");
            break;
        }

        sanitize_input(input, sanitized_output);
        print_sanitized_output(sanitized_output);
    }
}

int main() {
    run_sanitizer();
    return 0;
}