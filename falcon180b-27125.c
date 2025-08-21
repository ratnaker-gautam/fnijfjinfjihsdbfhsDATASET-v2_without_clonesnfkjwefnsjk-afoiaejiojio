//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LENGTH 100
#define MAX_SANITIZED_LENGTH (MAX_INPUT_LENGTH * 2)

int main() {
    char input[MAX_INPUT_LENGTH];
    char sanitized[MAX_SANITIZED_LENGTH];

    printf("Welcome to the C User Input Sanitizer!\n");
    printf("This program will sanitize your input to prevent SQL injection attacks.\n");
    printf("Enter a string to sanitize: ");

    // Read input from user
    fgets(input, MAX_INPUT_LENGTH, stdin);

    // Sanitize input
    sanitize_input(input, sanitized);

    // Print sanitized input
    printf("Sanitized input: %s\n", sanitized);

    return 0;
}

// Sanitize input by replacing special characters with their HTML entities
void sanitize_input(char* input, char* sanitized) {
    int input_length = strlen(input);
    int sanitized_length = 0;

    // Loop through each character in the input string
    for (int i = 0; i < input_length; i++) {
        char c = input[i];

        // Check if character is a special character
        if (c == '<' || c == '>' || c == '&' || c == '"') {
            // Replace special character with its HTML entity
            switch (c) {
                case '<':
                    strcat(sanitized, "&lt;");
                    break;
                case '>':
                    strcat(sanitized, "&gt;");
                    break;
                case '&':
                    strcat(sanitized, "&amp;");
                    break;
                case '"':
                    strcat(sanitized, "&quot;");
                    break;
                default:
                    strcat(sanitized, &c);
                    break;
            }
        } else {
            // Copy non-special characters as is
            strcat(sanitized, &c);
        }

        // Increment sanitized length
        sanitized_length++;
    }

    // Add null terminator to sanitized string
    sanitized[sanitized_length] = '\0';
}