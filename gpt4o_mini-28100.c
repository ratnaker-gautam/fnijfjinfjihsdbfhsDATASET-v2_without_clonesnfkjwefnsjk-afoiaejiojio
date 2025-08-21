//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define MAX_SANITIZED_LENGTH 2048

// Function to check if a character is valid in a URL component
int is_valid_url_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || c == ':' || c == '/' || c == '?' || c == '&' || c == '=' || c == '%');
}

// URL Sanitization function
char* sanitize_url(const char* url) {
    char* sanitized_url = (char*)malloc(MAX_SANITIZED_LENGTH);
    if (!sanitized_url) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    size_t j = 0;
    for (size_t i = 0; i < strlen(url); i++) {
        // If the character is valid, add it to the sanitized URL
        if (is_valid_url_char(url[i])) {
            sanitized_url[j++] = url[i];
        } else if (url[i] == ' ') {
            // Replace spaces with %20 (URL Encoding)
            if (j + 3 < MAX_SANITIZED_LENGTH) {
                sanitized_url[j++] = '%';
                sanitized_url[j++] = '2';
                sanitized_url[j++] = '0';
            } else {
                fprintf(stderr, "Sanitized URL exceeds the maximum length!\n");
                free(sanitized_url);
                exit(EXIT_FAILURE);
            }
        }
        // Note: we could also handle other illegal characters here if needed
    }
    sanitized_url[j] = '\0'; // Null-terminate the string
    return sanitized_url;
}

// Function to check if the structure of the URL is valid
int is_valid_url_structure(const char* url) {
    if (strncmp(url, "http://", 7) != 0 && strncmp(url, "https://", 8) != 0) {
        return 0; // Must start with http:// or https://
    }
    return 1;
}

// Main function
int main() {
    char url[MAX_URL_LENGTH];

    printf("Enter a URL to sanitize:\n");
    fgets(url, sizeof(url), stdin);
    url[strcspn(url, "\n")] = 0; // Remove newline character

    // Validate URL structure
    if (!is_valid_url_structure(url)) {
        fprintf(stderr, "Invalid URL structure. It must start with http:// or https://\n");
        return EXIT_FAILURE;
    }

    // Sanitize the URL
    char* sanitized_url = sanitize_url(url);
    printf("Sanitized URL: %s\n", sanitized_url);

    // Free the allocated memory for sanitized URL
    free(sanitized_url);

    return EXIT_SUCCESS;
}