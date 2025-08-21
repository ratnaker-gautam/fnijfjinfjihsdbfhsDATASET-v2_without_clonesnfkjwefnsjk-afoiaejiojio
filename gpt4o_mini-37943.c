//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Maximum allowed length for a URL
#define MAX_URL_LENGTH 2048

// Function prototypes
bool is_valid_url_char(char c);
void sanitize_url(const char *input_url, char *output_url);

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    fgets(input_url, sizeof(input_url), stdin);

    // Remove newline character if present
    size_t length = strlen(input_url);
    if (length > 0 && input_url[length - 1] == '\n') {
        input_url[length - 1] = '\0';
    }

    // Sanitize the URL
    sanitize_url(input_url, sanitized_url);

    // Output the sanitized URL
    printf("Sanitized URL: %s\n", sanitized_url);

    return 0;
}

// Function to determine if a character is valid in a URL
bool is_valid_url_char(char c) {
    // Allow alphanumeric characters, some special characters and reserved characters
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
           (c == '-') || (c == '_') || (c == '.') || (c == '~') || 
           (c == '!') || (c == '*') || (c == '\'') || (c == '(') || (c == ')') ||
           (c == ';') || (c == ':') || (c == '@') || (c == '&') || (c == '=') ||
           (c == '+') || (c == '$') || (c == ',') || (c == '?') || (c == '/') ||
           (c == '#') || (c == '[') || (c == ']');
}

// Function to sanitize the input URL
void sanitize_url(const char *input_url, char *output_url) {
    size_t i, j = 0;
    char encoded[4];

    for (i = 0; input_url[i] != '\0'; i++) {
        if (is_valid_url_char(input_url[i])) {
            // If valid character, copy it to output
            output_url[j++] = input_url[i];
        } else {
            // Encode invalid character in the format %XX
            snprintf(encoded, sizeof(encoded), "%%%02X", (unsigned char)input_url[i]);
            output_url[j++] = encoded[0];
            output_url[j++] = encoded[1];
            output_url[j++] = encoded[2];
            output_url[j++] = encoded[3];
        }
    }
    output_url[j] = '\0'; // Null-terminate the sanitized URL
}