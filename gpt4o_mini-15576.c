//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is valid in a URL
int is_valid_url_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || 
            c == '!' || c == '*' || c == '\'' || c == '(' || c == ')' || 
            c == ';' || c == ':' || c == '@' || c == '&' || c == '=' || 
            c == '+' || c == '$' || c == ',' || c == '/' || c == '?' || 
            c == '#' || c == '[' || c == ']' || c == '%' || c == ' ');
}

// Function to sanitize a URL
void sanitize_url(const char *input, char *output) {
    char *ptr = output;

    while (*input) {
        if (is_valid_url_char(*input)) {
            if (*input == ' ') {
                *ptr++ = '%';
                *ptr++ = '2';
                *ptr++ = '0';
            } else {
                *ptr++ = *input;
            }
        } else {
            printf("Invalid character detected: %c\n", *input);
        }
        input++;
    }
    *ptr = '\0'; // Null-terminate the sanitized string
}

// Main function to demonstrate URL sanitization
int main() {
    char input[MAX_URL_LENGTH];
    char output[MAX_URL_LENGTH];

    printf("Welcome to the URL Sanitizer!\n");
    printf("----------------------------------\n");
    printf("Please enter a URL to sanitize (max length %d): ", MAX_URL_LENGTH - 1);
    
    if (fgets(input, sizeof(input), stdin) == NULL) {
        fprintf(stderr, "Error reading URL input.\n");
        return EXIT_FAILURE;
    }

    // Remove trailing newline
    input[strcspn(input, "\n")] = '\0';

    printf("Sanitizing the URL: %s\n", input);
    sanitize_url(input, output);

    printf("Sanitized URL: %s\n", output);
    printf("Thank you for using the URL Sanitizer!\n");
    printf("----------------------------------\n");

    return EXIT_SUCCESS;
}