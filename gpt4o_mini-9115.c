//GPT-4o-mini DATASET v1.0 Category: URL Sanitizer ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_URL_LENGTH 2048

// Function to check if a character is valid in a URL
bool is_valid_url_char(char c) {
    // Valid characters include alphanumeric, '.', '-', '_', '~', and reserved characters.
    // Add or modify the conditions as per your requirement.
    return (isalnum(c) || c == '.' || c == '-' || c == '_' || c == '~' ||
            c == ':' || c == '/' || c == '?' || c == '#' || c == '[' ||
            c == ']' || c == '@' || c == '!' || c == '$' || c == '&' ||
            c == '\'' || c == '(' || c == ')' || c == '*' || c == '+' ||
            c == ',' || c == ';' || c == '=');
}

// Function to sanitize the URL by removing invalid characters
void sanitize_url(const char *url, char *sanitized_url) {
    size_t j = 0;

    for (size_t i = 0; i < strlen(url) && j < MAX_URL_LENGTH - 1; i++) {
        if (is_valid_url_char(url[i])) {
            sanitized_url[j++] = url[i];
        }
    }
    sanitized_url[j] = '\0'; // Null-terminate the sanitized URL
}

// Function to prompt user for a URL and sanitize it
void prompt_and_sanitize_url() {
    char url[MAX_URL_LENGTH];
    char sanitized_url[MAX_URL_LENGTH];

    printf("Welcome to the Peaceful URL Sanitizer!\n");
    printf("Please enter a URL:\n");
    fgets(url, sizeof(url), stdin);

    // Remove newline character if present
    size_t len = strlen(url);
    if (len > 0 && url[len - 1] == '\n') {
        url[len - 1] = '\0';
    }

    sanitize_url(url, sanitized_url);

    printf("Sanitized URL: %s\n", sanitized_url);
}

int main() {
    // Call the function to prompt user and sanitize URL
    prompt_and_sanitize_url();
    return 0;
}