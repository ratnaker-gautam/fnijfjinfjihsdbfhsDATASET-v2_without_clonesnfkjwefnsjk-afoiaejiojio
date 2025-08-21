//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function prototypes
void sanitize_url(char *input, char *output);
int is_valid_url_character(char c);

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    
    // Read the input URL
    if (fgets(input_url, sizeof(input_url), stdin) != NULL) {
        // Remove the newline character if present
        size_t len = strlen(input_url);
        if (len > 0 && input_url[len - 1] == '\n') {
            input_url[len - 1] = '\0';
        }

        // Sanitize the input URL
        sanitize_url(input_url, sanitized_url);

        // Output the sanitized URL
        printf("Sanitized URL: %s\n", sanitized_url);
    } else {
        fprintf(stderr, "Error reading the input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

void sanitize_url(char *input, char *output) {
    char *ptr = output;

    // Iterate through each character in the input
    while (*input) {
        // Check if the character is valid
        if (is_valid_url_character(*input)) {
            *ptr++ = *input; // Copy valid character to output
        } else {
            // Replace invalid character with a placeholder (e.g., "_")
            *ptr++ = '_';
        }
        input++;
    }
    *ptr = '\0'; // Null terminate the sanitized output
}

int is_valid_url_character(char c) {
    // Define valid characters in a URL
    return (isalnum(c) || c == '-' || c == '.' || c == '_' || 
            c == '~' || c == ':' || c == '/' || c == '?' || 
            c == '#' || c == '[' || c == ']' || c == '@' || 
            c == '!' || c == '$' || c == '&' || c == '\'' || 
            c == '(' || c == ')' || c == '*' || c == '+' || 
            c == ',' || c == ';' || c == '=');
}