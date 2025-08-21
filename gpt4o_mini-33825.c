//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SANITIZED_URL_LENGTH 2048

// Function to check if a character is valid in a URL
int is_valid_url_char(char c) {
    return isalnum(c) || c == '.' || c == '/' || c == ':' || c == '-' || c == '_' || c == '~' ||
           c == '?' || c == '&' || c == '=' || c == '%' || c == '#';
}

// Function to sanitize the URL
void sanitize_url(const char* input_url, char* sanitized_url) {
    int j = 0; // Index for sanitized URL
    for (int i = 0; input_url[i] != '\0' && i < MAX_URL_LENGTH; i++) {
        if (is_valid_url_char(input_url[i])) {
            sanitized_url[j++] = input_url[i];
        } else {
            // Replace invalid character with an underscore
            sanitized_url[j++] = '_';
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the string
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[SANITIZED_URL_LENGTH];

    printf("Enter the URL to sanitize: ");
    if (fgets(input_url, sizeof(input_url), stdin) != NULL) {
        // Remove the newline character if present
        size_t len = strlen(input_url);
        if (len > 0 && input_url[len - 1] == '\n') {
            input_url[len - 1] = '\0';
        }

        // Sanitize the URL
        sanitize_url(input_url, sanitized_url);

        // Output the sanitized URL
        printf("Sanitized URL: %s\n", sanitized_url);
    } else {
        fprintf(stderr, "Error reading input URL.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}