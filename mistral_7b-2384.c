//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_INPUT_SIZE 1024

void sanitize_input(char *input, int depth);

int main(int argc, char *argv[]) {
    char user_input[MAX_INPUT_SIZE];
    printf("Enter your input: ");
    fgets(user_input, MAX_INPUT_SIZE, stdin);

    // Remove newline character from fgets
    size_t newline_index = strcspn(user_input, "\n");
    user_input[newline_index] = '\0';

    printf("Input length: %d\n", (int)strlen(user_input));
    sanitize_input(user_input, 0);

    return 0;
}

void sanitize_input(char *input, int depth) {
    int len = strlen(input);

    if (len == 0) {
        printf("Sanitized input: %s\n", "");
        return;
    }

    if (depth > 1000) { // Prevent infinite recursion
        printf("Error: Input validation failed due to excessive recursion depth\n");
        return;
    }

    if (isalnum(*input) || *input == ' ' || *input == '\t') { // Allow alphanumeric characters, space, and tab
        sanitize_input(input + 1, depth + 1);
    } else {
        printf("Invalid character '%c' found in input. Sanitizing...\n", *input);
        int i;
        for (i = 0; i < len; i++) {
            if (*(input + i) != '\0') { // Replace invalid character with an asterisk
                *(input + i) = '*';
            }
        }

        printf("Sanitized input: %s\n", input);
        sanitize_input(input + 1, depth + 1);
    }
}