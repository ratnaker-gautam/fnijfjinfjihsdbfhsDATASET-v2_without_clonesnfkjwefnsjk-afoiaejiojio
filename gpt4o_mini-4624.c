//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SANITIZED_URL_LENGTH 2048

// Function to check if a character is valid in a URL
int is_valid_url_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' ||
            c == '~' || c == ':' || c == '/' || c == '?' ||
            c == '#' || c == '[' || c == ']' || c == '@' ||
            c == '!' || c == '$' || c == '&' || c == '\'' ||
            c == '(' || c == ')' || c == '*' || c == '+' ||
            c == ',' || c == ';' || c == '=');
}

// Function to sanitize the URL
void sanitize_url(const char *url, char *sanitized_url) {
    int sanitized_index = 0;
    size_t url_length = strlen(url);

    for (size_t i = 0; i < url_length && sanitized_index < SANITIZED_URL_LENGTH - 1; i++) {
        char current_char = url[i];

        // Check if the character is valid
        if (is_valid_url_char(current_char)) {
            sanitized_url[sanitized_index++] = current_char;
        } else {
            // Replace invalid characters with '_'
            sanitized_url[sanitized_index++] = '_';
        }
    }

    // Null terminator for the sanitized URL
    sanitized_url[sanitized_index] = '\0';
}

// Function to display results
void display_sanitization_results(const char *original_url, const char *sanitized_url) {
    printf("Original URL:   %s\n", original_url);
    printf("Sanitized URL:  %s\n", sanitized_url);
}

int main() {
    char original_url[MAX_URL_LENGTH];
    char sanitized_url[SANITIZED_URL_LENGTH];

    // Prompt the user for a URL
    printf("Enter a URL to sanitize: ");
    fgets(original_url, MAX_URL_LENGTH, stdin);

    // Remove trailing newline if present
    size_t len = strlen(original_url);
    if (len > 0 && original_url[len - 1] == '\n') {
        original_url[len - 1] = '\0';
    }

    // Sanitize the URL
    sanitize_url(original_url, sanitized_url);

    // Display the results
    display_sanitization_results(original_url, sanitized_url);

    return 0;
}