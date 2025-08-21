//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is a valid URL character
int is_valid_url_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' ||
            c == '!' || c == '*' || c == '\'' || c == '(' || c == ')' ||
            c == ';' || c == ':' || c == '@' || c == '&' || c == '=' ||
            c == '+' || c == '$' || c == ',');
}

// Function to sanitize the URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    size_t j = 0;
    for (size_t i = 0; i < strlen(input_url); i++) {
        char current_char = input_url[i];

        // Check if the character is valid
        if (is_valid_url_char(current_char)) {
            sanitized_url[j++] = current_char;
        } else {
            // Encode special characters
            snprintf(&sanitized_url[j], MAX_URL_LENGTH - j, "%%%02X", (unsigned char)current_char);
            j += 3; // Move forward by 3 for the encoded character
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized string
}

// Function to validate the URL scheme
int is_valid_scheme(const char *url) {
    return (strstr(url, "http://") == url || strstr(url, "https://") == url);
}

// Main function
int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    if (fgets(input_url, sizeof(input_url), stdin) != NULL) {
        // Remove trailing newline character
        input_url[strcspn(input_url, "\n")] = '\0';

        // Validate URL scheme
        if (!is_valid_scheme(input_url)) {
            printf("Error: URL must start with http:// or https://.\n");
            return EXIT_FAILURE;
        }

        // Sanitize the URL
        sanitize_url(input_url, sanitized_url);

        // Output the sanitized URL
        printf("Sanitized URL: %s\n", sanitized_url);
    } else {
        printf("Error reading input URL.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}