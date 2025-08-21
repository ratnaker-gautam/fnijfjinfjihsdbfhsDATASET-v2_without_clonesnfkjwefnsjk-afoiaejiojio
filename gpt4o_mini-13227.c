//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048
#define SANITIZED_URL_LENGTH MAX_URL_LENGTH + 1

// Function to check if a character is a safe character in a URL
int is_safe_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || 
            c == ':' || c == '/' || c == '?' || c == '&' 
            || c == '=' || c == '+' || c == '#' || c == ';');
}

// Function to sanitize a URL
void sanitize_url(const char *url, char *sanitized_url) {
    if (url == NULL || sanitized_url == NULL) {
        fprintf(stderr, "Error: Invalid input\n");
        return;
    }

    size_t j = 0;
    for (size_t i = 0; i < strlen(url) && j < SANITIZED_URL_LENGTH - 1; i++) {
        if (is_safe_char(url[i])) {
            sanitized_url[j++] = url[i];
        } else {
            // Replace unsafe characters with a placeholder (e.g., '_')
            sanitized_url[j++] = '_';
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized string
}

// Function to print the results
void print_results(const char *url, const char *sanitized_url) {
    printf("Original URL: %s\n", url);
    printf("Sanitized URL: %s\n", sanitized_url);
}

int main() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[SANITIZED_URL_LENGTH];

    printf("Enter a URL to sanitize: ");
    if (fgets(url, sizeof(url), stdin) != NULL) {
        url[strcspn(url, "\n")] = 0; // Remove trailing newline character
        sanitize_url(url, sanitized_url);
        print_results(url, sanitized_url);
    } else {
        fprintf(stderr, "Error reading URL.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}