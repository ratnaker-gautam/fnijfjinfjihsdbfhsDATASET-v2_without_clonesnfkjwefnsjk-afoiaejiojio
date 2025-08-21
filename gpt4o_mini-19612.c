//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define constants for URL sanitization
#define MAX_URL_LENGTH 2048
#define FORBIDDEN_CHARS "!\"#$%&'()*+,/<:;=?@[\\]^{|}~ "

// Function to check if a character is a valid URL character
int is_valid_url_char(char c) {
    return (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~' || c == '%' || c == ':'
            || c == '/' || c == '?' || c == '&' || c == '=');
}

// Function to sanitize a URL
void sanitize_url(const char *input_url, char *sanitized_url) {
    int j = 0;
    for (int i = 0; i < strlen(input_url); i++) {
        char current_char = input_url[i];
        if (is_valid_url_char(current_char)) {
            sanitized_url[j++] = current_char;
        } else {
            snprintf(&sanitized_url[j], 4, "%%%02X", (unsigned char)current_char);
            j += 3; // Move j ahead by 3 for the '%XX' encoding
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized string
}

// Function to display the sanitized URL
void display_sanitized_url(const char *original_url, const char *sanitized_url) {
    printf("Original URL: %s\n", original_url);
    printf("Sanitized URL: %s\n", sanitized_url);
}

int main() {
    char input_url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH * 3]; // Allocate more space for percent-encoded characters

    printf("Enter a URL to sanitize: ");
    if (fgets(input_url, sizeof(input_url), stdin) == NULL) {
        fprintf(stderr, "Error reading URL.\n");
        return EXIT_FAILURE;
    }

    // Remove trailing newline character from fgets
    size_t len = strlen(input_url);
    if (len > 0 && input_url[len - 1] == '\n') {
        input_url[len - 1] = '\0';
    }

    // Check for length
    if (strlen(input_url) > MAX_URL_LENGTH) {
        fprintf(stderr, "Error: URL exceeds maximum length of %d characters.\n", MAX_URL_LENGTH);
        return EXIT_FAILURE;
    }

    // Sanitize the URL
    sanitize_url(input_url, sanitized_url);

    // Display the sanitized URL
    display_sanitized_url(input_url, sanitized_url);

    return EXIT_SUCCESS;
}