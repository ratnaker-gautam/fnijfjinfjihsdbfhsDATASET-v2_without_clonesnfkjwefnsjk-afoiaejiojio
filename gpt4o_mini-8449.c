//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is safe in a URL
int is_safe_char(char c) {
    // Allowed characters in a URL
    return isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' ||
           c == ':' || c == '/' || c == '?' || c == '#' || c == '[' ||
           c == ']' || c == '@' || c == '!' || c == '$' || c == '&' ||
           c == '\'' || c == '(' || c == ')' || c == '*' || c == '+' ||
           c == ',' || c == ';' || c == '=';
}

// Function to sanitize a URL
void sanitize_url(const char *input_url, char *output_url) {
    const char *hex_digits = "0123456789ABCDEF";
    char *p = output_url;
    
    while (*input_url) {
        if (is_safe_char(*input_url)) {
            *p++ = *input_url;
        } else {
            // Convert unsafe character to its percent-encoded form
            *p++ = '%';
            *p++ = hex_digits[(*input_url >> 4) & 0x0F];
            *p++ = hex_digits[*input_url & 0x0F];
        }
        input_url++;
    }
    *p = '\0'; // Null-terminate the output string
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    if (fgets(input_url, sizeof(input_url), stdin) == NULL) {
        fprintf(stderr, "Error reading URL.\n");
        return EXIT_FAILURE;
    }

    // Remove the newline character if present
    size_t len = strlen(input_url);
    if (len > 0 && input_url[len - 1] == '\n') {
        input_url[len - 1] = '\0';
    }

    // Sanitize the input URL
    sanitize_url(input_url, sanitized_url);

    printf("Sanitized URL: %s\n", sanitized_url);
    return EXIT_SUCCESS;
}