//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 1024
#define WHITELIST_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-.,;:!?@#$%^&*()"

// Function to sanitize input
void sanitize_input(char* input) {
    int i, j;
    char sanitized_input[MAX_INPUT_LENGTH];
    bool is_whitelist_char;

    // Initialize sanitized_input to empty string
    for (i = 0; i < MAX_INPUT_LENGTH; i++) {
        sanitized_input[i] = '\0';
    }

    // Loop through each character in input
    for (i = 0; input[i]!= '\0'; i++) {
        // Check if character is in whitelist
        is_whitelist_char = false;
        for (j = 0; WHITELIST_CHARS[j]!= '\0'; j++) {
            if (input[i] == WHITELIST_CHARS[j]) {
                is_whitelist_char = true;
                break;
            }
        }

        // If character is not in whitelist, replace with underscore
        if (!is_whitelist_char) {
            sanitized_input[i] = '_';
        } else {
            sanitized_input[i] = input[i];
        }
    }

    // Copy sanitized_input to input
    strcpy(input, sanitized_input);
}

// Function to get user input
char* get_input(void) {
    char input[MAX_INPUT_LENGTH];
    printf("Enter your input: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    return input;
}

// Main function
int main(void) {
    char* input;

    // Loop until user enters valid input
    while (true) {
        input = get_input();
        sanitize_input(input);

        // Check if input is empty after sanitization
        if (strlen(input) == 0) {
            printf("Input cannot be empty.\n");
        } else {
            printf("Sanitized input: %s\n", input);
            break;
        }
    }

    return 0;
}