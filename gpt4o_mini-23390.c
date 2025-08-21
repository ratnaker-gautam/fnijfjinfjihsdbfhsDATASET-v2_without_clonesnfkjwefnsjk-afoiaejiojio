//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is allowed in a URL
int is_valid_char(char c) {
    // Valid characters: alphanumeric, '.', '-', '_', '~', ':', '/', '?', '#', '[', ']', '@', '!', '$', '&', '\'', '(', ')', '*', '+', ',', ';', '=', '%'
    return (isalnum(c) || c == '.' || c == '-' || c == '_' || c == '~' ||
           c == ':' || c == '/' || c == '?' || c == '#' || c == '[' ||
           c == ']' || c == '@' || c == '!' || c == '$' || c == '&' ||
           c == '\'' || c == '(' || c == ')' || c == '*' || c == '+' ||
           c == ',' || c == ';' || c == '=' || c == '%');
}

// Function to sanitize the URL
void sanitize_url(const char *input_url, char *output_url) {
    size_t len = strlen(input_url);
    size_t output_index = 0;

    // Clear the output before using it
    memset(output_url, 0, MAX_URL_LENGTH);

    // Allow only valid characters and encode if necessary
    for (size_t i = 0; i < len && output_index < MAX_URL_LENGTH - 1; i++) {
        char c = input_url[i];
        if (is_valid_char(c)) {
            output_url[output_index++] = c;
        } else {
            // Encode the character as %XX
            output_index += snprintf(&output_url[output_index], 
                                      MAX_URL_LENGTH - output_index, 
                                      "%%%02X", (unsigned char)c);
        }
    }

    output_url[output_index] = '\0'; // Null-terminate the sanitized URL
}

// Function to print the sanitized URL
void print_sanitized_url(const char *input_url) {
    char sanitized_url[MAX_URL_LENGTH];

    sanitize_url(input_url, sanitized_url);

    printf("Original URL: %s\n", input_url);
    printf("Sanitized URL: %s\n", sanitized_url);
}

int main() {
    char input_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize:\n");
    if (fgets(input_url, sizeof(input_url), stdin) != NULL) {
        // Remove trailing newline character
        size_t len = strlen(input_url);
        if (len > 0 && input_url[len - 1] == '\n') {
            input_url[len - 1] = '\0';
        }

        print_sanitized_url(input_url);
    } else {
        fprintf(stderr, "Error reading URL input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}